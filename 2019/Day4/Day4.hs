import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.List (group)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

-- The digits never decrease, so equal digits are always next to each other
groupSizes :: String -> [Int]
groupSizes = map length . group

neverDecreases :: String -> Bool
neverDecreases password = and (zipWith (<=) password (tail password))

main :: IO ()
main = do
    [path] <- getArgs
    [low, high] <- map read . splitOn '-' . strip <$> readFile path

    let sizes = [groupSizes password | number <- [low .. high :: Int], let password = show number, neverDecreases password]
        part1Res = length (filter ((>= 2) . maximum) sizes)
        part2Res = length (filter (2 `elem`) sizes)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
