import Data.List (foldl', isSuffixOf)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- A directory is its path from the root, backwards: names repeat in different places of the tree
type Path = [String]

data State = State {currDir :: Path, dirs :: [Path], files :: Map.Map Path Int}

step :: State -> String -> State
step state line = case words line of
    ["$", "cd", "/"] -> state {currDir = []}
    ["$", "cd", ".."] -> state {currDir = tail (currDir state)}
    ["$", "cd", name] -> state {currDir = name : currDir state}
    ["$", _] -> state
    ["dir", name] -> state {dirs = (name : currDir state) : dirs state}
    [size, _] -> state {files = Map.insertWith (+) (currDir state) (read size) (files state)}
    _ -> state

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let final = foldl' step (State [] [] Map.empty) fileContent
        -- A directory has the files of every directory inside it
        sizeFilesDir dir = sum [size | (filesDir, size) <- Map.toList (files final), dir `isSuffixOf` filesDir]
        allSizes = map sizeFilesDir ([] : dirs final)
        used = sizeFilesDir []

        -- The disk has 70000000, and the update needs 30000000 free
        toFree = 30000000 - (70000000 - used)
        part1Res = sum [size | size <- allSizes, size <= 100000]
        part2Res = minimum [size | size <- allSizes, size >= toFree]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
