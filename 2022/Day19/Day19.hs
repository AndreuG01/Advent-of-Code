import Data.Char (isDigit)
import System.Environment (getArgs)

ceilDiv :: Int -> Int -> Int
ceilDiv a b = if a <= 0 then 0 else (a + b - 1) `div` b

groupsOf7 :: [a] -> [[a]]
groupsOf7 xs = case splitAt 7 xs of
    (group, rest) | length group == 7 -> group : groupsOf7 rest
    _ -> []

mostGeodes :: [Int] -> Int -> Int
mostGeodes [_, oreOre, clayOre, obsidianOre, obsidianClay, geodeOre, geodeObsidian] totalTime = search 0 totalTime 0 0 0 1 0 0 0
  where
    maxOre = maximum [oreOre, clayOre, obsidianOre, geodeOre]

    -- Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
    -- A geode robot is counted as all the geodes it will open, so geodes need no other state.
    -- best goes through every branch, in order, and comes back improved
    search best0 time ore clay obsidian oreRobots clayRobots obsidianRobots geodes
        -- Even building a geode robot every minute from now on would not be enough
        | geodes + time * (time - 1) `div` 2 <= best = best
        | otherwise = oreBranch (clayBranch (obsidianBranch (geodeBranch best)))
      where
        best = max best0 geodes
        later wait = (ore + oreRobots * wait, clay + clayRobots * wait, obsidian + obsidianRobots * wait)

        geodeBranch b
            | obsidianRobots > 0 && wait < time =
                let (o, c, ob) = later wait
                 in search b (time - wait) (o - geodeOre) c (ob - geodeObsidian) oreRobots clayRobots obsidianRobots (geodes + time - wait)
            | otherwise = b
          where
            wait = max (ceilDiv (geodeOre - ore) oreRobots) (ceilDiv (geodeObsidian - obsidian) obsidianRobots) + 1

        obsidianBranch b
            | clayRobots > 0 && obsidianRobots < geodeObsidian && wait < time =
                let (o, c, ob) = later wait
                 in search b (time - wait) (o - obsidianOre) (c - obsidianClay) ob oreRobots clayRobots (obsidianRobots + 1) geodes
            | otherwise = b
          where
            wait = max (ceilDiv (obsidianOre - ore) oreRobots) (ceilDiv (obsidianClay - clay) clayRobots) + 1

        -- No need for more robots of a type than what can be spent in a minute
        clayBranch b
            | clayRobots < obsidianClay && wait < time =
                let (o, c, ob) = later wait
                 in search b (time - wait) (o - clayOre) c ob oreRobots (clayRobots + 1) obsidianRobots geodes
            | otherwise = b
          where
            wait = ceilDiv (clayOre - ore) oreRobots + 1

        oreBranch b
            | oreRobots < maxOre && wait < time =
                let (o, c, ob) = later wait
                 in search b (time - wait) (o - oreOre) c ob (oreRobots + 1) clayRobots obsidianRobots geodes
            | otherwise = b
          where
            wait = ceilDiv (oreOre - ore) oreRobots + 1
mostGeodes _ _ = 0

main :: IO ()
main = do
    [path] <- getArgs
    text <- readFile path

    -- Every blueprint has 7 numbers, whatever the line breaks are
    let blueprints = groupsOf7 (map read (words (map (\c -> if isDigit c then c else ' ') text)))
        part1Res = sum [head blueprint * mostGeodes blueprint 24 | blueprint <- blueprints]
        part2Res = product [mostGeodes blueprint 32 | blueprint <- take 3 blueprints]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
