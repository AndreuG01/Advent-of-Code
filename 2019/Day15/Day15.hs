import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Control.Monad
import Data.Array.IO
import Data.Foldable (toList)
import Data.IORef
import Data.Sequence (Seq, (|>))
import qualified Data.Sequence as Seq
import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map
import Data.Set (Set)
import qualified Data.Set as Set

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

readProgram :: FilePath -> IO [Int]
readProgram path = map read . splitOn ',' . strip <$> readFile path

data Intcode = Intcode
    { memory :: IORef (IOUArray Int Int)
    , ip :: IORef Int
    , base :: IORef Int
    , inputs :: IORef (Seq Int)
    , outputs :: IORef (Seq Int)
    , halted :: IORef Bool
    }

newIntcode :: [Int] -> IO Intcode
newIntcode program = do
    array <- newListArray (0, length program - 1) program
    Intcode <$> newIORef array <*> newIORef 0 <*> newIORef 0
        <*> newIORef Seq.empty <*> newIORef Seq.empty <*> newIORef False

getAt :: Intcode -> Int -> IO Int
getAt computer address = do
    array <- readIORef (memory computer)
    (_, high) <- getBounds array
    if address <= high then readArray array address else return 0

setAt :: Intcode -> Int -> Int -> IO ()
setAt computer address value = do
    array <- readIORef (memory computer)
    (_, high) <- getBounds array
    when (address > high) $ do
        -- Addresses past the end read as 0, so the memory grows with zeros
        bigger <- newArray (0, max address (2 * high + 1)) 0
        forM_ [0 .. high] $ \i -> readArray array i >>= writeArray bigger i
        writeIORef (memory computer) bigger
    current <- readIORef (memory computer)
    writeArray current address value

addressOf :: Intcode -> Int -> IO Int
addressOf computer offset = do
    pointer <- readIORef (ip computer)
    instruction <- getAt computer pointer
    -- The digits above the opcode give the mode of each parameter
    let mode = instruction `div` (10 ^ (offset + 1)) `mod` 10
    parameter <- getAt computer (pointer + offset)
    case mode of
        0 -> return parameter
        1 -> return (pointer + offset)
        _ -> (+ parameter) <$> readIORef (base computer)

-- Runs until the program halts, or until it needs an input it doesn't have
run :: Intcode -> IO ()
run computer = do
    pointer <- readIORef (ip computer)
    opcode <- (`mod` 100) <$> getAt computer pointer
    waiting <- Seq.null <$> readIORef (inputs computer)
    let parameter offset = addressOf computer offset >>= getAt computer
        jump to = writeIORef (ip computer) to
    if opcode == 99
        then writeIORef (halted computer) True
        else unless (opcode == 3 && waiting) $ do
            case opcode of
                _ | opcode `elem` [1, 2, 7, 8] -> do
                    a <- parameter 1
                    b <- parameter 2
                    let value = case opcode of
                            1 -> a + b
                            2 -> a * b
                            7 -> fromEnum (a < b)
                            _ -> fromEnum (a == b)
                    target <- addressOf computer 3
                    setAt computer target value
                    jump (pointer + 4)
                3 -> do
                    queue <- readIORef (inputs computer)
                    writeIORef (inputs computer) (Seq.drop 1 queue)
                    target <- addressOf computer 1
                    setAt computer target (Seq.index queue 0)
                    jump (pointer + 2)
                4 -> do
                    value <- parameter 1
                    modifyIORef' (outputs computer) (|> value)
                    jump (pointer + 2)
                _ | opcode == 5 || opcode == 6 -> do
                    condition <- (/= 0) <$> parameter 1
                    if condition == (opcode == 5) then parameter 2 >>= jump else jump (pointer + 3)
                9 -> do
                    value <- parameter 1
                    modifyIORef' (base computer) (+ value)
                    jump (pointer + 2)
                _ -> return ()
            run computer

pushInputs :: Intcode -> [Int] -> IO ()
pushInputs computer values = modifyIORef' (inputs computer) (\queue -> foldl (|>) queue values)

pushText :: Intcode -> String -> IO ()
pushText computer text = pushInputs computer (map fromEnum text)

-- Returns the outputs so far, and forgets them
takeOutputs :: Intcode -> IO [Int]
takeOutputs computer = do
    values <- readIORef (outputs computer)
    writeIORef (outputs computer) Seq.empty
    return (toList values)

lastOutput :: Intcode -> IO Int
lastOutput computer = do
    values <- readIORef (outputs computer)
    return (Seq.index values (Seq.length values - 1))

isHalted :: Intcode -> IO Bool
isHalted computer = readIORef (halted computer)

type Cell = (Int, Int)

move :: Int -> Cell
move 1 = (0, -1)
move 2 = (0, 1)
move 3 = (-1, 0)
move _ = (1, 0)

opposite :: Int -> Int
opposite 1 = 2
opposite 2 = 1
opposite 3 = 4
opposite _ = 3

send :: Intcode -> Int -> IO Int
send droid command = do
    pushInputs droid [command]
    run droid
    lastOutput droid

-- Depth first, walking back after every open cell, to know the whole map
explore :: Intcode -> IORef (Set Cell) -> IORef Cell -> Cell -> IO ()
explore droid openCells oxygen (x, y) = forM_ [1 .. 4] $ \command -> do
    let (dx, dy) = move command
        cell = (x + dx, y + dy)
    known <- Set.member cell <$> readIORef openCells
    unless known $ do
        status <- send droid command
        unless (status == 0) $ do
            modifyIORef' openCells (Set.insert cell)
            when (status == 2) (writeIORef oxygen cell)
            explore droid openCells oxygen cell
            void (send droid (opposite command))

distancesFrom :: Set Cell -> Cell -> Map Cell Int
distancesFrom openCells start = go (Map.singleton start 0) (Seq.singleton start)
  where
    go distances queue = case Seq.viewl queue of
        Seq.EmptyL -> distances
        current@(x, y) Seq.:< rest ->
            let next = [cell | command <- [1 .. 4], let (dx, dy) = move command, let cell = (x + dx, y + dy), Set.member cell openCells, not (Map.member cell distances)]
                newDistances = foldl (\known cell -> Map.insert cell (distances Map.! current + 1) known) distances next
             in go newDistances (foldl (|>) rest next)

main :: IO ()
main = do
    [path] <- getArgs
    program <- readProgram path

    droid <- newIntcode program
    openCells <- newIORef (Set.singleton (0, 0))
    oxygen <- newIORef (0, 0)
    explore droid openCells oxygen (0, 0)

    cells <- readIORef openCells
    target <- readIORef oxygen
    let part1Res = distancesFrom cells (0, 0) Map.! target
        part2Res = maximum (Map.elems (distancesFrom cells target))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
