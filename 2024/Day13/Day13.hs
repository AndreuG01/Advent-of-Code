import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

-- Number of presses of each button, or (0, 0) if the prize can't be reached with whole presses
solve :: Int -> Int -> Int -> Int -> Int -> Int -> (Int, Int)
solve a1 b1 a2 b2 bigA bigB
    | top `rem` bottom /= 0 = (0, 0)
    | (bigA - a1 * x) `rem` b1 /= 0 = (0, 0)
    | otherwise = (x, (bigA - a1 * x) `quot` b1)
  where
    top = b1 * bigB - b2 * bigA
    bottom = b1 * a2 - b2 * a1
    x = top `quot` bottom

-- The numbers of a line, the ones after a '+' or '='
readValues :: String -> [Int]
readValues = map read . words . map (\char -> if isDigit char then char else ' ')

machines :: [String] -> [[Int]]
machines (buttonA : buttonB : prize : rest) = concatMap readValues [buttonA, buttonB, prize] : machines (drop 1 rest)
machines _ = []

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let tokens (x, y) = x * 3 + y
        part1Res = sum [tokens (solve a1 b1 a2 b2 bigA bigB) | [a1, a2, b1, b2, bigA, bigB] <- machines fileContent]
        part2Res = sum [tokens (solve a1 b1 a2 b2 (bigA + 10000000000000) (bigB + 10000000000000)) | [a1, a2, b1, b2, bigA, bigB] <- machines fileContent]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
