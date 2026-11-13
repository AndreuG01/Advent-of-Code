import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Control.Monad
import Data.Array.IO
import Data.Foldable (toList)
import Data.IORef
import Data.Sequence (Seq, (|>))
import qualified Data.Sequence as Seq
import Data.Maybe (isNothing)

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

chunksOf :: Int -> [a] -> [[a]]
chunksOf _ [] = []
chunksOf size values = take size values : chunksOf size (drop size values)

main :: IO ()
main = do
    [path] <- getArgs
    program <- readProgram path

    computers <- forM [0 .. 49] $ \address -> do
        computer <- newIntcode program
        pushInputs computer [address]
        return computer

    let visit (idle, nat, part1) computer = do
            waiting <- not . Seq.null <$> readIORef (inputs computer)
            unless waiting (pushInputs computer [-1])
            run computer
            packets <- chunksOf 3 <$> takeOutputs computer
            let deliver (natSoFar, part1SoFar) [destination, x, y]
                    | destination == 255 = return (Just (x, y), if isNothing natSoFar then y else part1SoFar)
                    | otherwise = pushInputs (computers !! destination) [x, y] >> return (natSoFar, part1SoFar)
                deliver state _ = return state
            (newNat, newPart1) <- foldM deliver (nat, part1) packets
            return (idle && not waiting && null packets, newNat, newPart1)

        network nat lastY part1 = do
            (idle, newNat, newPart1) <- foldM visit (True, nat, part1) computers
            case newNat of
                Just (x, y) | idle ->
                    if Just y == lastY
                        then return (newPart1, y)
                        else pushInputs (head computers) [x, y] >> network newNat (Just y) newPart1
                _ -> network newNat lastY newPart1

    (part1Res, part2Res) <- network Nothing Nothing 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
