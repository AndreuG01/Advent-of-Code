import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Control.Monad
import Data.Array.IO
import Data.Foldable (toList)
import Data.IORef
import Data.Sequence (Seq, (|>))
import qualified Data.Sequence as Seq
import Data.Bits (shiftL, testBit, (.&.))
import Data.Char (isDigit)
import Data.List (isPrefixOf, isSuffixOf, stripPrefix, tails)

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

-- Taking any of these ends the game
dangerous :: [String]
dangerous = ["infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"]

opposite :: String -> String
opposite "north" = "south"
opposite "south" = "north"
opposite "east" = "west"
opposite _ = "east"

send :: Intcode -> String -> IO String
send droid command = do
    unless (null command) (pushText droid (command ++ "\n"))
    run droid
    map toEnum <$> takeOutputs droid

parseRoom :: String -> (String, [String], [String])
parseRoom text = (name, reverse doors, reverse items)
  where
    textLines = lines text
    name = last [take (length line - 6) (drop 3 line) | line <- textLines, "== " `isPrefixOf` line, " ==" `isSuffixOf` line, length line > 6]
    (_, doors, items) = foldl section (True, [], []) textLines
    section (inDoors, ds, is) line
        | line == "Doors here lead:" = (True, ds, is)
        | line == "Items here:" = (False, ds, is)
        | "- " `isPrefixOf` line = if inDoors then (inDoors, drop 2 line : ds, is) else (inDoors, ds, drop 2 line : is)
        | otherwise = (inDoors, ds, is)

-- The passcode comes after the word "typing"
findPasscode :: String -> Maybe Int
findPasscode text = case [digits | rest <- tails text, Just after <- [stripPrefix "typing " rest], let digits = takeWhile isDigit after, not (null digits)] of
    digits : _ -> Just (read digits)
    [] -> Nothing

main :: IO ()
main = do
    [path] <- getArgs
    program <- readProgram path
    droid <- newIntcode program

    visited <- newIORef []
    carried <- newIORef []
    checkpointPath <- newIORef []
    floorDirection <- newIORef ""

    -- Walks every room picking up everything safe, and comes back
    let explore text roomPath = do
            let (name, doors, items) = parseRoom text
            modifyIORef' visited (name :)
            forM_ items $ \item -> unless (item `elem` dangerous) $ do
                void (send droid ("take " ++ item))
                modifyIORef' carried (++ [item])
            let wayBack = if null roomPath then "" else opposite (last roomPath)
            if name == "Security Checkpoint"
                then do
                    -- The only door that isn't the way back goes to the floor that weighs us
                    writeIORef checkpointPath roomPath
                    writeIORef floorDirection (head [door | door <- doors, door /= wayBack])
                else forM_ [door | door <- doors, null roomPath || door /= wayBack] $ \door -> do
                    nextRoom <- send droid door
                    let (nextName, _, _) = parseRoom nextRoom
                    known <- elem nextName <$> readIORef visited
                    unless known (explore nextRoom (roomPath ++ [door]))
                    void (send droid (opposite door))

    firstRoom <- send droid ""
    explore firstRoom []
    readIORef checkpointPath >>= mapM_ (send droid)

    -- Try every combination of items on the floor
    items <- readIORef carried
    direction <- readIORef floorDirection
    mapM_ (\item -> send droid ("drop " ++ item)) items
    let try holding combination
            | combination >= (1 :: Int) `shiftL` length items = return 0
            | otherwise = do
                forM_ (zip [0 ..] items) $ \(i, item) -> do
                    let held = testBit holding i
                        wanted = testBit combination i
                    when (held && not wanted) (void (send droid ("drop " ++ item)))
                    when (not held && wanted) (void (send droid ("take " ++ item)))
                answer <- findPasscode <$> send droid direction
                case answer of
                    Just passcode -> return passcode
                    Nothing -> try combination (combination + 1)
    part1Res <- try 0 0

    -- Part 2 has no puzzle: its star only needs the other 49 stars
    let part2Res = "Merry Christmas"

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
