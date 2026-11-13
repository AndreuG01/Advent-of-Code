import Data.Array
import System.Environment (getArgs)

type Grid = Array (Int, Int) Char

-- Walks away from a tree. Returns how many trees are seen and if the view reaches the edge
look :: Grid -> (Int, Int) -> (Int, Int) -> (Int, Bool)
look trees (i, j) (di, dj) = go (i + di) (j + dj) 0
  where
    go row column score
        | not (inRange (bounds trees) (row, column)) = (score, True)
        | trees ! (row, column) >= trees ! (i, j) = (score + 1, False)
        | otherwise = go (row + di) (column + dj) (score + 1)

main :: IO ()
main = do
    [path] <- getArgs
    rowsText <- words <$> readFile path

    let rows = length rowsText
        columns = length (head rowsText)
        trees = listArray ((0, 0), (rows - 1, columns - 1)) (concat rowsText)
        views = [map (look trees tree) [(0, -1), (0, 1), (-1, 0), (1, 0)] | tree <- indices trees]
        part1Res = length [() | view <- views, any snd view]
        part2Res = maximum [product (map fst view) | view <- views]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
