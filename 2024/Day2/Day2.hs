import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

-- Valid if all increasing or decreasing, that is, all differences are positive or negative
isValid1 :: [Int] -> Bool
isValid1 nums = (all (> 0) diffs || all (< 0) diffs) && all (\diff -> abs diff >= 1 && abs diff <= 3) diffs
  where
    diffs = zipWith (-) (drop 1 nums) nums

isValid2 :: [Int] -> Bool
isValid2 nums = any isValid1 [take i nums ++ drop (i + 1) nums | i <- [0 .. length nums - 1]]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let reports = map (map read . words) fileContent :: [[Int]]
        part1Res = length (filter isValid1 reports)
        part2Res = length (filter isValid2 reports)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
