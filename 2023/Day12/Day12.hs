import Data.Array
import Data.List (intercalate)
import System.Environment (getArgs)

-- Dynamic programming: ways ! (pos, group) = ways to place the groups from group on
-- in the arrangement from pos on. The array is lazy, so each cell is computed once
countArrangements :: String -> [Int] -> Int
countArrangements text combinationsList = ways ! (0, 0)
  where
    len = length text
    groups = length combinationsList
    arrangement = listArray (0, len - 1) text
    combinations = listArray (0, groups - 1) combinationsList
    ways = array ((0, 0), (len + 1, groups)) [((pos, group), count pos group) | pos <- [0 .. len + 1], group <- [0 .. groups]]
    count pos group
        | pos >= len = if group == groups then 1 else 0
        | otherwise = operational + damaged
      where
        spring = arrangement ! pos
        operational = if spring /= '#' then ways ! (pos + 1, group) else 0 -- This spring can be operational
        -- A group can start here, with one operational spring after it
        end = pos + combinations ! group
        fits = end <= len && all (\i -> arrangement ! i /= '.') [pos .. end - 1]
        damaged
            | spring /= '.' && group < groups && fits && (end == len || arrangement ! end /= '#') = ways ! (end + 1, group + 1)
            | otherwise = 0

splitOn :: Char -> String -> [String]
splitOn sep text = case break (== sep) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn sep rest

main :: IO ()
main = do
    [path] <- getArgs
    rows <- map ((\[arrangement, groups] -> (arrangement, map read (splitOn ',' groups))) . words) . lines <$> readFile path

    let part1Res = sum [countArrangements arrangement combinations | (arrangement, combinations) <- rows]

        -- Part 2: five copies of the row, joined by ?
        part2Res = sum [countArrangements (intercalate "?" (replicate 5 arrangement)) (concat (replicate 5 combinations)) | (arrangement, combinations) <- rows]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
