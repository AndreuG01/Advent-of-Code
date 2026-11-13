import Data.List (foldl')
import Numeric (readHex)
import System.Environment (getArgs)

-- Shoelace formula for the area inside the path, and Pick's theorem to add the
-- outer half of the trench
lagoonSize :: [(Char, Int)] -> Int
lagoonSize plan = abs area `div` 2 + perimeter `div` 2 + 1
  where
    (_, _, area, perimeter) = foldl' step (0, 0, 0, 0) plan
    step (row, col, total, edges) (direction, meters) =
        let (rowDir, colDir) = case direction of
                'R' -> (0, 1)
                'D' -> (1, 0)
                'L' -> (0, -1)
                _ -> (-1, 0)
            newRow = row + rowDir * meters
            newCol = col + colDir * meters
         in (newRow, newCol, total + row * newCol - newRow * col, edges + meters)

-- Part 2: (#70c710) means 0x70c71 meters in direction 0
hexStep :: String -> (Char, Int)
hexStep color = ("RDLU" !! read [color !! 7], fst (head (readHex (take 5 (drop 2 color)))))

main :: IO ()
main = do
    [path] <- getArgs
    rows <- map words . lines <$> readFile path

    let plan = [(head direction, read meters) | [direction, meters, _] <- rows]
        hexPlan = [hexStep color | [_, _, color] <- rows]

    putStrLn ("Part 1 res: " ++ show (lagoonSize plan))
    putStrLn ("Part 2 res: " ++ show (lagoonSize hexPlan))
