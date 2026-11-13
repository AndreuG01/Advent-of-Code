import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as M
import qualified Data.Set as S
import System.Environment (getArgs)

-- (x, y) for every rule x|y: x has to come before y
type Rules = S.Set (Int, Int)

splitOn :: Char -> String -> [String]
splitOn sep text = case break (== sep) text of
    (part, []) -> [part]
    (part, _ : rest) -> part : splitOn sep rest

part1 :: Rules -> [Int] -> Int
part1 rules line
    | or [S.member (line !! i, line !! j) rules | i <- [0 .. length line - 1], j <- [0 .. i - 1]] = 0
    | otherwise = line !! (length line `div` 2)

part2 :: Rules -> [Int] -> Int
part2 rules line = goodSorting !! (length goodSorting `div` 2)
  where
    mapping = M.fromList [(v, length [other | other <- line, S.member (v, other) rules]) | v <- line]
    goodSorting = sortPages [elem | elem <- line, mapping M.! elem == 0] mapping -- Reversed

    sortPages [] _ = []
    sortPages (curr : queue) counts = curr : sortPages (queue ++ added) counts'
      where
        (counts', added) = foldl release (counts, []) line
        release (current, ready) val
            | S.member (val, curr) rules =
                let left = current M.! val - 1
                 in (M.insert val left current, if left == 0 then ready ++ [val] else ready)
            | otherwise = (current, ready)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let (ruleLines, rest) = break null fileContent
        rules = S.fromList [(read x, read y) | line <- ruleLines, let [x, y] = splitOn '|' line]
        updates = map (map read . splitOn ',') (drop 1 rest) :: [[Int]]

        part1Res = sum (map (part1 rules) updates)
        part2Res = sum [part2 rules pages | pages <- updates, part1 rules pages == 0]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
