import System.Environment (getArgs)

-- How many of my numbers are winning numbers
points :: String -> Int
points line = length (filter (`elem` winNums) myNums)
  where
    numbers = drop 1 (dropWhile (/= ':') line)
    (winText, _ : myText) = break (== '|') numbers
    winNums = words winText
    myNums = words myText

-- Every instance of a card wins one copy of each of the next cards. The second
-- argument is how many instances of each card we have
countCards :: [Int] -> [Int] -> [Int]
countCards [] _ = []
countCards (point : rest) (copies : others) = copies : countCards rest (zipWith (+) (replicate point copies ++ repeat 0) others)
countCards _ [] = []

main :: IO ()
main = do
    [path] <- getArgs
    cards <- map points . lines <$> readFile path

    let part1Res = sum [2 ^ (point - 1) | point <- cards, point > 0] :: Int
        part2Res = sum (countCards cards (map (const 1) cards))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
