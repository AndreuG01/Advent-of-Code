import Data.Array
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every run of digits in the text
naturals :: String -> [Int]
naturals [] = []
naturals text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : naturals after
    | otherwise = naturals rest

-- Each region type forbids the tool with its same number
torch :: Int
torch = 1

-- The region types of the cave up to (width - 1, height - 1). The erosion
-- levels refer to each other, which a lazy array allows directly
regions :: Int -> Int -> Int -> Int -> Int -> Array (Int, Int) Int
regions depth targetX targetY width height = fmap (`mod` 3) erosion
  where
    erosion = listArray ((0, 0), (width - 1, height - 1)) [level x y | (x, y) <- range ((0, 0), (width - 1, height - 1))] :: Array (Int, Int) Int
    level x y = (geologic x y + depth) `mod` 20183
    geologic x y
        | (x, y) == (0, 0) || (x, y) == (targetX, targetY) = 0
        | y == 0 = x * 16807
        | x == 0 = y * 48271
        | otherwise = erosion ! (x - 1, y) * erosion ! (x, y - 1)

-- Dijkstra over (x, y, tool) inside the cave above. Returns the time to the
-- target and whether the search reached the edge before finding it, in which
-- case a path going further out could be shorter
rescue :: Array (Int, Int) Int -> Int -> Int -> (Int, Bool)
rescue region targetX targetY = go (Set.singleton (0, start)) (Map.singleton start 0) False
  where
    start = (0, 0, torch)
    (_, (maxX, maxY)) = bounds region
    go queue times touchedEdge = case Set.minView queue of
        Nothing -> (0, touchedEdge)
        Just ((time, state@(x, y, tool)), rest)
            | state == (targetX, targetY, torch) -> (time, touchedEdge)
            | time > times Map.! state -> go rest times touchedEdge
            | otherwise ->
                let -- Change to the other tool allowed here
                    moves =
                        (time + 7, (x, y, 3 - region ! (x, y) - tool))
                            : [ (time + 1, (nx, ny, tool))
                              | (nx, ny) <- [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
                              , nx >= 0 && ny >= 0 && nx <= maxX && ny <= maxY
                              , region ! (nx, ny) /= tool
                              ]
                    better = [(t, s) | (t, s) <- moves, maybe True (t <) (Map.lookup s times)]
                    queue' = foldr Set.insert rest better
                    times' = foldr (\(t, s) -> Map.insert s t) times better
                 in go queue' times' (touchedEdge || x == maxX || y == maxY)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [depth, targetX, targetY] = naturals fileContent

        part1Res = sum [region ! (x, y) | x <- [0 .. targetX], y <- [0 .. targetY]]
          where
            region = regions depth targetX targetY (targetX + 1) (targetY + 1)

        -- The Python's cave has no edge. Here the cave doubles until the
        -- search no longer reaches its edge
        search width height =
            let (time, touchedEdge) = rescue (regions depth targetX targetY width height) targetX targetY
             in if touchedEdge then search (2 * width) (2 * height) else time
        part2Res = search (2 * targetX + 2) (2 * targetY + 2)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
