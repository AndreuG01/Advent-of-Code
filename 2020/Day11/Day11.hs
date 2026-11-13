import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

directions :: [(Int, Int)]
directions = [(-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1)]

type Grid = Array (Int, Int) Char

-- Seats are numbered row * cols + col, so they fit in an IntSet
seatNumber :: Grid -> (Int, Int) -> Int
seatNumber grid (row, col) = row * cols + col
  where
    cols = snd (snd (bounds grid)) + 1

adjacentSeats :: Grid -> (Int, Int) -> [Int]
adjacentSeats grid (row, col) =
    [seatNumber grid cell | (dRow, dCol) <- directions, let cell = (row + dRow, col + dCol), inRange (bounds grid) cell, grid ! cell /= '.']

visibleSeats :: Grid -> (Int, Int) -> [Int]
visibleSeats grid (row, col) = concatMap look directions
  where
    look (dRow, dCol) = take 1 [seatNumber grid cell | cell <- takeWhile (inRange (bounds grid)) [(row + dRow * k, col + dCol * k) | k <- [1 ..]], grid ! cell /= '.']

simulate :: Grid -> (Grid -> (Int, Int) -> [Int]) -> Int -> Int
simulate grid neighboursOf tolerance = go IntSet.empty
  where
    -- The neighbours of a seat never change, so they are found only once
    neighbours = IntMap.fromList [(seatNumber grid cell, neighboursOf grid cell) | (cell, char) <- assocs grid, char /= '.']
    go occupied
        | newOccupied == occupied = IntSet.size occupied
        | otherwise = go newOccupied
      where
        newOccupied = IntSet.fromList [seat | (seat, seats) <- IntMap.toList neighbours, let count = length (filter (`IntSet.member` occupied) seats), let taken = IntSet.member seat occupied, (not taken && count == 0) || (taken && count < tolerance)]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let rows = lines fileContent
        grid = listArray ((0, 0), (length rows - 1, length (head rows) - 1)) (concat rows)
        part1Res = simulate grid adjacentSeats 4
        part2Res = simulate grid visibleSeats 5

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
