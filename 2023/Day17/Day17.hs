import Data.Array.Unboxed (UArray, bounds, listArray, (!))
import Data.Char (digitToInt)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.Set as Set
import System.Environment (getArgs)

-- Dijkstra. After each move the crucible must turn, so the state only needs
-- the position and whether the last move was horizontal or vertical. The set
-- works as the priority queue: (heat, row, col, vertical)
leastHeatLoss :: UArray (Int, Int) Int -> Int -> Int -> Int
leastHeatLoss grid minStraight maxStraight = go (Set.fromList [(0, 0, 0, 0), (0, 0, 0, 1)]) IntMap.empty
  where
    (_, (lastRow, lastCol)) = bounds grid
    go queue best = case Set.minView queue of
        Nothing -> -1
        Just ((heat, row, col, vertical), rest)
            | row == lastRow && col == lastCol -> heat
            | maybe False (<= heat) (IntMap.lookup key best) -> go rest best
            | otherwise -> go (foldr Set.insert rest moves) (IntMap.insert key heat best)
          where
            key = (row * (lastCol + 1) + col) * 2 + vertical
            -- Turn and go straight for every allowed distance, on both sides
            moves = concatMap side [-1, 1]
            side sign =
                let cells = takeWhile inside [(row + (if vertical == 1 then 0 else sign * steps), col + (if vertical == 1 then sign * steps else 0)) | steps <- [1 .. maxStraight]]
                    heats = tail (scanl (+) heat (map (grid !) cells))
                 in [(newHeat, newRow, newCol, 1 - vertical) | (steps, (newRow, newCol), newHeat) <- zip3 [1 ..] cells heats, steps >= minStraight]
            inside (newRow, newCol) = newRow >= 0 && newRow <= lastRow && newCol >= 0 && newCol <= lastCol

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let grid = listArray ((0, 0), (length fileContent - 1, length (head fileContent) - 1)) (map digitToInt (concat fileContent))

    putStrLn ("Part 1 res: " ++ show (leastHeatLoss grid 1 3))
    putStrLn ("Part 2 res: " ++ show (leastHeatLoss grid 4 10))
