import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.List (foldl', sortOn)
import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

type Point = (Int, Int)

-- Asteroids in the same direction hide each other: only the closest is visible
byDirection :: [Point] -> Point -> Map Point [Point]
byDirection asteroids (sx, sy) =
    Map.fromListWith (flip (++)) [(direction, [asteroid]) | asteroid@(x, y) <- asteroids, asteroid /= (sx, sy), let direction = reduce (x - sx) (y - sy)]
  where
    reduce dx dy = let divisor = gcd dx dy in (dx `div` divisor, dy `div` divisor)

-- 0 is straight up, and y grows downwards
clockwiseAngle :: Point -> Double
clockwiseAngle (dx, dy) =
    let angle = atan2 (fromIntegral dx) (fromIntegral (-dy))
     in if angle >= 0 then angle else angle + 2 * pi

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let asteroids = [(x, y) | (y, line) <- zip [0 ..] (lines fileContent), (x, char) <- zip [0 ..] line, char == '#']

        -- The first asteroid that sees the most
        visible asteroid = Map.size (byDirection asteroids asteroid)
        station = foldl' (\best asteroid -> if visible asteroid > visible best then asteroid else best) (head asteroids) asteroids
        directions = byDirection asteroids station
        part1Res = Map.size directions

        distance (x, y) = abs (x - fst station) + abs (y - snd station)

        -- The n-th asteroid in a direction is vaporized on the n-th turn of the laser
        vaporized = sortOn (\(turn, angle, _) -> (turn, angle))
            [ (turn, clockwiseAngle direction, asteroid)
            | (direction, group) <- Map.toList directions
            , (turn, asteroid) <- zip [0 :: Int ..] (sortOn distance group)
            ]
        part2Res = case drop 199 vaporized of
            (_, _, (x, y)) : _ -> x * 100 + y
            [] -> 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
