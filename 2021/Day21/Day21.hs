import Data.Array
import System.Environment (getArgs)

-- How many of the 27 ways of rolling three times give each total, starting at total 3
rollWays :: [Int]
rollWays = [1, 3, 6, 7, 6, 3, 1]

-- Part 1: the practice game with the deterministic die
practice :: [Int] -> [Int] -> Int -> Int -> Int
practice positions scores rolls player
    | newScore >= 1000 = scores !! (1 - player) * (rolls + 3)
    | otherwise = practice (update positions newPosition) (update scores newScore) (rolls + 3) (1 - player)
  where
    total = sum [roll `mod` 100 + 1 | roll <- [rolls .. rolls + 2]]
    newPosition = (positions !! player + total) `mod` 10
    newScore = scores !! player + newPosition + 1
    update values value = [if i == player then value else old | (i, old) <- zip [0 ..] values]

-- The universes won by (the player about to move, the other player), for every state of the game
universes :: Array (Int, Int, Int, Int) (Int, Int)
universes = table
  where
    limits = ((0, 0, 0, 0), (9, 20, 9, 20))
    table = listArray limits [countWins state | state <- range limits]
    countWins (position, score, otherPosition, otherScore) = foldr addRoll (0, 0) (zip [0 ..] rollWays)
      where
        addRoll (i, ways) (wins, otherWins)
            | newScore >= 21 = (wins + ways, otherWins)
            | otherwise = (wins + ways * nextWins, otherWins + ways * nextOther)
          where
            newPosition = (position + i + 3) `mod` 10
            newScore = score + newPosition + 1
            (nextOther, nextWins) = table ! (otherPosition, otherScore, newPosition, newScore)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    -- From 0 to 9, so it can wrap with mod
    let start = [read (last (words line)) - 1 | line <- fileContent]
        part1Res = practice start [0, 0] 0 0
        (firstWins, secondWins) = universes ! (head start, 0, start !! 1, 0)
        part2Res = max firstWins secondWins

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
