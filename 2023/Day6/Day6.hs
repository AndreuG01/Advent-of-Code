{-# LANGUAGE BangPatterns #-}

import System.Environment (getArgs)

computeCombinations :: Int -> Int -> Int
computeCombinations time distance = go 0 0
  where
    go !j !res
        | j > time = res
        | j * (time - j) > distance = go (j + 1) (res + 1)
        | otherwise = go (j + 1) res

main :: IO ()
main = do
    [path] <- getArgs
    [times, distances] <- map (tail . words) . lines <$> readFile path

    let part1Res = product (zipWith computeCombinations (map read times) (map read distances))
        part2Res = computeCombinations (read (concat times)) (read (concat distances))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
