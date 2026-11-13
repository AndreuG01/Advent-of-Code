import System.Environment (getArgs)

caught :: Int -> (Int, Int) -> Bool
-- A scanner is back at the top every 2 * (range - 1) picoseconds
caught delay (depth, scanRange) = (depth + delay) `mod` (2 * (scanRange - 1)) == 0

parseLayer :: String -> (Int, Int)
parseLayer line = (read depth, read scanRange)
  where
    [depth, scanRange] = words (filter (/= ':') line)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let layers = map parseLayer (lines fileContent)
        part1Res = sum [depth * scanRange | (depth, scanRange) <- layers, caught 0 (depth, scanRange)]
        part2Res = head [delay | delay <- [0 ..], not (any (caught delay) layers)]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
