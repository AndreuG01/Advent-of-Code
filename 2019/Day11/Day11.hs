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

font :: [(String, Char)]
font =
    [ (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C')
    , ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G')
    , ("#..##..######..##..##..#", 'H'), (".###..#...#...#...#..###", 'I'), ("..##...#...#...##..#.##.", 'J')
    , ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O')
    , ("###.#..##..####.#...#...", 'P'), ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S')
    , ("#..##..##..##..##..#.##.", 'U'), ("#...#....#.#..#...#...#.", 'Y'), ("####...#..#..#..#...####", 'Z')
    ]

-- Letters are 4 wide and 6 tall, with 1 empty column between them
readLetters :: [String] -> String
readLetters image =
    [ maybe '?' id (lookup shape font)
    | start <- [0, 5 .. length (head image) - 1]
    , let shape = concat [take 4 (drop start row ++ repeat '.') | row <- image]
    , '#' `elem` shape
    ]

paint :: [Int] -> Int -> IO (Map (Int, Int) Int)
paint program startColour = do
    robot <- newIntcode program
    let loop panels (x, y) (dx, dy) = do
            done <- isHalted robot
            if done
                then return panels
                else do
                    pushInputs robot [Map.findWithDefault 0 (x, y) panels]
                    run robot
                    [colour, turn] <- drop 0 . lastTwo <$> takeOutputs robot
                    -- y grows downwards
                    let (ndx, ndy) = if turn == 1 then (-dy, dx) else (dy, -dx)
                    loop (Map.insert (x, y) colour panels) (x + ndx, y + ndy) (ndx, ndy)
    loop (Map.singleton (0, 0) startColour) (0, 0) (0, -1)
  where
    lastTwo values = drop (length values - 2) values

main :: IO ()
main = do
    [path] <- getArgs
    program <- readProgram path

    part1Res <- Map.size <$> paint program 0

    panels <- paint program 1
    let white = [panel | (panel, colour) <- Map.toList panels, colour == 1]
        minX = minimum (map fst white)
        minY = minimum (map snd white)
        maxX = maximum (map fst white)
        image = [[if Map.findWithDefault 0 (x, y) panels == 1 then '#' else '.' | x <- [minX .. maxX]] | y <- [minY .. minY + 5]]
        part2Res = readLetters image

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
