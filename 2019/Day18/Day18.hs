import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Array (Array, bounds, listArray, (!), (//))
import Data.Bits (complement, shiftL, shiftR, (.&.), (.|.))
import Data.Char (isLower, isUpper, ord)
import qualified Data.IntMap.Strict as IntMap
import Data.List (foldl')
import qualified Data.Sequence as Seq
import qualified Data.Set as Set

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

type Grid = Array (Int, Int) Char

-- Places are numbers: 0 to 25 are the keys, 26 onwards the robots
firstRobot :: Int
firstRobot = 26

-- A state keeps the keys in the low 26 bits and 5 bits per robot above them
placeShift :: Int -> Int
placeShift robot = 26 + 5 * robot

keyMask :: Int
keyMask = 1 `shiftL` 26 - 1

-- One edge per key: (key, steps to the key, doors in the way as a bit mask)
edgesFrom :: Grid -> (Int, Int) -> [(Int, Int, Int)]
edgesFrom grid start = go (Set.singleton start) (Seq.singleton (start, 0, 0))
  where
    go seen queue = case Seq.viewl queue of
        Seq.EmptyL -> []
        ((y, x), steps, doors) Seq.:< rest ->
            let next = [cell | cell <- [(y, x + 1), (y, x - 1), (y + 1, x), (y - 1, x)], grid ! cell /= '#', not (Set.member cell seen)]
                newSeen = foldr Set.insert seen next
                visit cell =
                    let char = grid ! cell
                        newDoors = if isUpper char then doors .|. 1 `shiftL` (ord char - ord 'A') else doors
                     in (cell, steps + 1, newDoors)
                visits = map visit next
                found = [(ord (grid ! cell) - ord 'a', newSteps, newDoors) | (cell, newSteps, newDoors) <- visits, isLower (grid ! cell)]
             in found ++ go newSeen (foldl (Seq.|>) rest visits)

shortestPath :: Grid -> Int
shortestPath grid = dijkstra (Set.singleton (0, start)) (IntMap.singleton start 0)
  where
    cells = [(cell, char) | (cell, char) <- assocs' grid]
    robots = [cell | (cell, '@') <- cells]
    keys = [(cell, char) | (cell, char) <- cells, isLower char]
    allKeys = foldl' (.|.) 0 [1 `shiftL` (ord char - ord 'a') | (_, char) <- keys]
    edges = IntMap.fromList ([(firstRobot + i, edgesFrom grid cell) | (i, cell) <- zip [0 ..] robots] ++ [(ord char - ord 'a', edgesFrom grid cell) | (cell, char) <- keys])
    start = foldl' (.|.) 0 [(firstRobot + i) `shiftL` placeShift i | i <- [0 .. length robots - 1]]

    -- Dijkstra over (where every robot is, which keys we have)
    dijkstra queue best = case Set.minView queue of
        Nothing -> 0
        Just ((steps, state), rest)
            | keysHeld == allKeys -> steps
            | steps > IntMap.findWithDefault maxBound state best -> dijkstra rest best
            | otherwise -> uncurry dijkstra (foldl' relax (rest, best) moves)
          where
            keysHeld = state .&. keyMask
            moves =
                [ (newState, steps + distance)
                | i <- [0 .. length robots - 1]
                , let shift = placeShift i
                , let place = state `shiftR` shift .&. 31
                , (key, distance, doors) <- edges IntMap.! place
                , let bit = 1 `shiftL` key
                , keysHeld .&. bit == 0
                , doors .&. complement keysHeld == 0
                , let newState = (state .&. complement (31 `shiftL` shift)) .|. key `shiftL` shift .|. bit
                ]
    relax (queue, best) (state, steps)
        | steps < IntMap.findWithDefault maxBound state best = (Set.insert (steps, state) queue, IntMap.insert state steps best)
        | otherwise = (queue, best)

assocs' :: Grid -> [((Int, Int), Char)]
assocs' grid = let ((y0, x0), (y1, x1)) = bounds grid in [((y, x), grid ! (y, x)) | y <- [y0 .. y1], x <- [x0 .. x1]]

main :: IO ()
main = do
    [path] <- getArgs
    rows <- lines . strip <$> readFile path

    let height = length rows
        width = length (head rows)
        grid = listArray ((0, 0), (height - 1, width - 1)) (concat rows) :: Grid
        part1Res = shortestPath grid

        -- Part 2 splits the entrance in four, if the 3x3 around it is open
        entrances = [cell | (cell, '@') <- assocs' grid]
        (y, x) = head entrances
        around = [grid ! (y + dy, x + dx) | dy <- [-1, 0, 1], dx <- [-1, 0, 1]]
        split = [((y + dy, x + dx), if dx /= 0 && dy /= 0 then '@' else '#') | dy <- [-1, 0, 1], dx <- [-1, 0, 1]]
        part2Res
            | length entrances == 1 && length (filter (== '.') around) == 8 = shortestPath (grid // split)
            | otherwise = 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
