import System.Environment (getArgs)

-- Every row of differences down to (and without) the one made of zeros
sequences :: [Int] -> [[Int]]
sequences nums = takeWhile (not . all (== 0)) (iterate differences nums)
  where
    differences row = zipWith (-) (tail row) row

-- Extrapolating forwards and backwards, from the bottom row to the top one
forwards, backwards :: [[Int]] -> Int
forwards = sum . map last
backwards = foldr (\sequence res -> head sequence - res) 0

main :: IO ()
main = do
    [path] <- getArgs
    allSequences <- map (sequences . map read . words) . lines <$> readFile path

    let part1Res = sum (map forwards allSequences)
        part2Res = sum (map backwards allSequences)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
