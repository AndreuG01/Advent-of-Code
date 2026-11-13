import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Char (isDigit)
import Data.List (transpose)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

type Axis = ([Int], [Int])

stepAxis :: Axis -> Axis
stepAxis (position, velocity) = (zipWith (+) position newVelocity, newVelocity)
  where
    newVelocity = [v + sum [signum (q - p) | q <- position] | (p, v) <- zip position velocity]

-- Every step can be undone, so the first repeated state is the initial one
axisPeriod :: [Int] -> Int
axisPeriod start = go 1 (stepAxis initial)
  where
    initial = (start, map (const 0) start)
    go steps state
        | state == initial = steps
        | otherwise = go (steps + 1) (stepAxis state)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let numbers line = map read (words (map (\char -> if isDigit char || char == '-' then char else ' ') line))
        positions = map numbers (lines fileContent) :: [[Int]]

        -- The axes don't depend on each other
        axes = [iterate stepAxis (axis, map (const 0) axis) !! 1000 | axis <- transpose positions]
        moved = transpose (map fst axes)
        velocities = transpose (map snd axes)
        part1Res = sum [sum (map abs position) * sum (map abs velocity) | (position, velocity) <- zip moved velocities]

        part2Res = foldl lcm 1 (map axisPeriod (transpose positions))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
