import Data.Char (isDigit)
import System.Environment (getArgs)

numbers :: String -> [Int]
numbers = map read . words . map (\c -> if isDigit c then c else ' ')

main :: IO ()
main = do
    [path] <- getArgs
    pairs <- map numbers . filter (not . null) . lines <$> readFile path

    let part1Res = length [() | [a1, a2, b1, b2] <- pairs, (b1 >= a1 && b2 <= a2) || (a1 >= b1 && a2 <= b2)]
        part2Res = length [() | [a1, a2, b1, b2] <- pairs, not (a2 < b1 || a1 > b2)]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
