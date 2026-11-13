import System.Environment (getArgs)

countIncreases :: [Int] -> Int
countIncreases values = length (filter id (zipWith (<) values (tail values)))

main :: IO ()
main = do
    [path] <- getArgs
    numbers <- map read . lines <$> readFile path

    let part1Res = countIncreases numbers
        windows = zipWith3 (\a b c -> a + b + c) numbers (tail numbers) (drop 2 numbers)
        part2Res = countIncreases windows

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
