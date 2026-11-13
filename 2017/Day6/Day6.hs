import Data.List (elemIndex)
import qualified Data.Map.Strict as Map
import Data.Maybe (fromJust)
import System.Environment (getArgs)

redistribute :: [Int] -> [Int]
redistribute banks = zipWith share [0 ..] banks
  where
    size = length banks
    blocks = maximum banks
    position = fromJust (elemIndex blocks banks) -- elemIndex returns the lowest bank on ties
    -- Every bank gets the same, and the first ones after position one more
    share i bank =
        (if i == position then 0 else bank)
            + blocks `div` size
            + (if (i - position - 1) `mod` size < blocks `mod` size then 1 else 0)

-- seen[configuration] = cycle in which it first appeared
findLoop :: Map.Map [Int] Int -> Int -> [Int] -> (Int, Int)
findLoop seen cycles banks = case Map.lookup banks seen of
    Just first -> (cycles, cycles - first)
    Nothing -> findLoop (Map.insert banks cycles seen) (cycles + 1) (redistribute banks)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let (part1Res, part2Res) = findLoop Map.empty 0 (map read (words fileContent))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
