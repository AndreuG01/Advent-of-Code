import Data.Char (digitToInt)
import Data.List (foldl')
import System.Environment (getArgs)

snafuToDecimal :: String -> Int
snafuToDecimal = foldl' (\number char -> number * 5 + digit char) 0
  where
    digit '=' = -2
    digit '-' = -1
    digit char = digitToInt char

decimalToSnafu :: Int -> String
decimalToSnafu 0 = ""
-- The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
decimalToSnafu number = decimalToSnafu ((number + 2) `div` 5) ++ ["=-012" !! ((number + 2) `mod` 5)]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let part1Res = decimalToSnafu (sum (map snafuToDecimal fileContent))
        part2Res = 0 :: Int -- Day 25 has no puzzle for part 2

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
