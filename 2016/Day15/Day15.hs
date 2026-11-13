import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, foldl', groupBy)
import Data.Function (on)
import System.Environment (getArgs)

numbers :: String -> [Int]
numbers line = [read group | group <- groupBy ((==) `on` isDigit) line, isDigit (head group)]

firstTime :: [(Int, Int)] -> Int
firstTime discs = fst (foldl' solve (0, 1) (zip [0 ..] discs))
  where
    -- The capsule reaches disc i at time + i + 1. Moving by the product of the
    -- sizes of the discs already solved keeps those at position 0
    solve (time, step) (i, (positions, start)) =
        (head [t | t <- iterate (+ step) time, (start + t + i + 1) `mod` positions == 0], step * positions)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
    let discs = [(found !! 1, found !! 3) | line <- lines fileContent, let found = numbers line]
        part1Res = firstTime discs
        part2Res = firstTime (discs ++ [(11, 0)])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
