import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let rows = map (map read . words) (lines fileContent) :: [[Int]]
        part1Res = sum [maximum row - minimum row | row <- rows]
        part2Res = sum [a `div` b | row <- rows, a <- row, b <- row, a /= b, a `mod` b == 0]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
