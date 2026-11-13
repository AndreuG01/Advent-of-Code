import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

countTrees :: [String] -> Int -> Int -> Int
countTrees grid right down = length (filter isTree (zip [0 ..] rows))
  where
    rows = [grid !! row | row <- [0, down .. length grid - 1]]
    isTree (i, row) = row !! ((i * right) `mod` length row) == '#' -- the pattern repeats to the right

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let grid = lines fileContent
        part1Res = countTrees grid 3 1
        part2Res = product [countTrees grid right down | (right, down) <- [(1, 1), (3, 1), (5, 1), (7, 1), (1, 2)]]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
