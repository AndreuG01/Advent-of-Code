import Data.Char (digitToInt, isDigit)
import Data.List (isPrefixOf, tails)
import System.Environment (getArgs)

digits :: [String]
digits = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"]

-- First and last number of a line, or 0 when it has none
lineValue :: [Int] -> Int
lineValue [] = 0
lineValue nums = head nums * 10 + last nums

nums1 :: String -> [Int]
nums1 line = [digitToInt c | c <- line, isDigit c]

-- Digits, and also numbers spelled with letters
nums2 :: String -> [Int]
nums2 line = concat [[digitToInt c | isDigit c] ++ [digit | (digit, val) <- zip [1 ..] digits, val `isPrefixOf` rest] | rest@(c : _) <- tails line]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let part1Res = sum (map (lineValue . nums1) fileContent)
        part2Res = sum (map (lineValue . nums2) fileContent)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
