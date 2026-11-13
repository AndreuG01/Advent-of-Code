import Data.Array.Unboxed
import qualified Data.IntMap.Strict as IntMap
import qualified Data.Set as Set
import System.Environment (getArgs)

lowestRisk :: (Int -> Int -> Int) -> Int -> Int -> Int
lowestRisk riskAt numRows numColumns = go (Set.singleton (0, 0, 0)) (IntMap.singleton 0 0)
  where
    -- Dijkstra: always continue from the cheapest point reached so far
    go queue bestRisk = case Set.minView queue of
        Nothing -> -1
        Just ((risk, row, column), rest)
            | row == numRows - 1 && column == numColumns - 1 -> risk
            | risk > bestRisk IntMap.! (row * numColumns + column) -> go rest bestRisk
            | otherwise -> uncurry go (foldl relax (rest, bestRisk) [(row + 1, column), (row - 1, column), (row, column + 1), (row, column - 1)])
          where
            relax (pending, best) (i, j)
                | i < 0 || i >= numRows || j < 0 || j >= numColumns = (pending, best)
                | maybe True (newRisk <) (IntMap.lookup key best) = (Set.insert (newRisk, i, j) pending, IntMap.insert key newRisk best)
                | otherwise = (pending, best)
              where
                newRisk = risk + riskAt i j
                key = i * numColumns + j

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numColumns = length (head fileContent)
        riskMatrix = listArray ((0, 0), (numRows - 1, numColumns - 1)) [read [char] | char <- concat fileContent] :: UArray (Int, Int) Int

        -- The real cave is the map repeated 5 times in each direction, with risks going up by one each time
        fullRisk i j = (riskMatrix ! (i `mod` numRows, j `mod` numColumns) + i `div` numRows + j `div` numColumns - 1) `mod` 9 + 1

        part1Res = lowestRisk (curry (riskMatrix !)) numRows numColumns
        part2Res = lowestRisk fullRisk (numRows * 5) (numColumns * 5)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
