import Data.List (foldl')
import System.Environment (getArgs)

data Reindeer = Reindeer
    { speed :: !Int
    , flyTime :: !Int
    , restTime :: !Int
    , distance :: !Int
    , secondsLeft :: !Int
    , flying :: !Bool
    , points :: !Int
    }

parse :: String -> Reindeer
parse line = Reindeer (read (ws !! 3)) fly (read (ws !! (length ws - 2))) 0 fly True 0
  where
    ws = words line
    fly = read (ws !! 6)

move :: Reindeer -> Reindeer
move reindeer
    | secondsLeft moved == 0 = switched -- Switch between flying and resting
    | otherwise = moved
  where
    flown = if flying reindeer then distance reindeer + speed reindeer else distance reindeer
    moved = reindeer {distance = flown, secondsLeft = secondsLeft reindeer - 1}
    nowFlying = not (flying moved)
    switched = moved {flying = nowFlying, secondsLeft = if nowFlying then flyTime moved else restTime moved}

-- One second: every reindeer moves, then the ones in the lead get a point
second :: [Reindeer] -> Int -> [Reindeer]
second reindeers _ = map award moved
  where
    moved = map move reindeers
    maxVal = maximum (map distance moved)
    award reindeer
        | distance reindeer == maxVal = reindeer {points = points reindeer + 1}
        | otherwise = reindeer

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    let final = foldl' second fileContent [1 .. 2503]
        part1Res = maximum (map distance final)
        part2Res = maximum (map points final)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
