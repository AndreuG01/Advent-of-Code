import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

boot :: String -> Int -> Int
boot fileContent dimensions = Set.size (iterate cycleOnce start !! 6)
  where
    -- Only the active cubes are stored, because the grid is infinite
    start = Set.fromList [[x, y] ++ replicate (dimensions - 2) 0 | (y, line) <- zip [0 ..] (lines fileContent), (x, char) <- zip [0 ..] line, char == '#']
    offsets = filter (any (/= 0)) (mapM (const [-1, 0, 1]) [1 .. dimensions])

    -- Every active cube adds 1 to all its neighbours
    cycleOnce active = Map.keysSet (Map.filterWithKey alive counts)
      where
        counts = Map.fromListWith (+) [(zipWith (+) cube offset, 1 :: Int) | cube <- Set.toList active, offset <- offsets]
        alive cube count = count == 3 || (count == 2 && Set.member cube active)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let part1Res = boot fileContent 3
        part2Res = boot fileContent 4

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
