import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

parseLine :: String -> (Int, Int, Int, Int)
parseLine line = (x1, y1, x2, y2)
  where
    [first, _, second] = words line
    (x1, y1) = read ("(" ++ first ++ ")")
    (x2, y2) = read ("(" ++ second ++ ")")

countOverlaps :: [(Int, Int, Int, Int)] -> Bool -> Int
countOverlaps segments diagonals = Map.size (Map.filter (> 1) allPointsCounter)
  where
    allPointsCounter = Map.fromListWith (+) [(point, 1 :: Int) | segment <- segments, point <- points segment]
    points (x1, y1, x2, y2)
        | x1 /= x2 && y1 /= y2 && not diagonals = []
        | otherwise =
            -- Each step moves x and y by -1, 0 or 1
            let stepX = signum (x2 - x1)
                stepY = signum (y2 - y1)
             in [(x1 + i * stepX, y1 + i * stepY) | i <- [0 .. max (abs (x2 - x1)) (abs (y2 - y1))]]

main :: IO ()
main = do
    [path] <- getArgs
    segments <- map parseLine . lines <$> readFile path

    let part1Res = countOverlaps segments False
        part2Res = countOverlaps segments True

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
