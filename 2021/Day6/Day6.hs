import System.Environment (getArgs)

-- The fish with timer 0 make new fish with timer 8, and start again at 6
step :: [Int] -> [Int]
step (newFish : rest) = take 6 rest ++ [rest !! 6 + newFish, rest !! 7, newFish]
step [] = []

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numbers = read ("[" ++ head fileContent ++ "]") :: [Int]
        -- Fish with the same timer behave the same, so only count how many there are
        fishPerTimer = [length (filter (== timer) numbers) | timer <- [0 .. 8]]
        days = iterate step fishPerTimer
        part1Res = sum (days !! 80)
        part2Res = sum (days !! 256)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
