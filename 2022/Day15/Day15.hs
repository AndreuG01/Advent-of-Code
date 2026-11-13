import Data.Char (isDigit)
import Data.List (foldl', isInfixOf, nub, sort)
import System.Environment (getArgs)

data Sensor = Sensor {sx, sy, bx, by, radius :: Int}

numbers :: String -> [Int]
numbers = map read . words . map (\c -> if isDigit c || c == '-' then c else ' ')

main :: IO ()
main = do
    [path] <- getArgs
    lineNumbers <- map numbers . filter (not . null) . lines <$> readFile path

    let sensors = [Sensor x y beaconX beaconY (abs (x - beaconX) + abs (y - beaconY)) | [x, y, beaconX, beaconY] <- lineNumbers]
        isExample = "example" `isInfixOf` path
        targetY = if isExample then 10 else 2000000
        limit = if isExample then 20 else 4000000

        covered x y = any (\s -> abs (sx s - x) + abs (sy s - y) <= radius s) sensors

        -- Part 1: join the ranges each sensor covers in the row
        ranges = sort [(sx s - reach, sx s + reach) | s <- sensors, let reach = radius s - abs (sy s - targetY), reach >= 0]
        join (total, coveredTo) (start, end) =
            let from = max start (coveredTo + 1)
             in if from <= end then (total + end - from + 1, end) else (total, coveredTo)
        inRow = fst (foldl' join (0, minBound `div` 2) ranges)
        part1Res = inRow - length (nub [bx s | s <- sensors, by s == targetY])

        -- Part 2: there is only one free spot, so it touches the outside edge of several sensors.
        -- Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
        rising = concat [[sy s - sx s + radius s + 1, sy s - sx s - radius s - 1] | s <- sensors]
        falling = concat [[sy s + sx s + radius s + 1, sy s + sx s - radius s - 1] | s <- sensors]
        spots =
            [ x * 4000000 + y
            | a <- rising
            , b <- falling
            , (b - a) `mod` 2 == 0
            , let x = (b - a) `div` 2
            , let y = (a + b) `div` 2
            , x >= 0 && x <= limit && y >= 0 && y <= limit
            , not (covered x y)
            ]
        part2Res = if null spots then 0 else last spots

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
