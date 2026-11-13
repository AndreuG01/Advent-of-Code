import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

fuelFor :: Int -> Int
fuelFor mass = mass `div` 3 - 2

-- The fuel also has mass, so keep adding fuel until it needs none
totalFuel :: Int -> Int
totalFuel mass = sum (takeWhile (> 0) (tail (iterate fuelFor mass)))

main :: IO ()
main = do
    [path] <- getArgs
    masses <- map read . lines . strip <$> readFile path

    let part1Res = sum (map fuelFor masses)
        part2Res = sum (map totalFuel masses)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
