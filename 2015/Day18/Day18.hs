import Data.Array.Unboxed (UArray, bounds, elems, inRange, listArray, range, (!), (//))
import Data.List (isInfixOf)
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Bool

turnOnCorners :: Grid -> Grid
turnOnCorners grid = grid // [((i, j), True) | i <- [0, maxI], j <- [0, maxJ]]
  where
    (_, (maxI, maxJ)) = bounds grid

neighborsOn :: Grid -> (Int, Int) -> Int
neighborsOn grid (i, j) =
    length [() | di <- [-1, 0, 1], dj <- [-1, 0, 1], (di, dj) /= (0, 0), let n = (i + di, j + dj), inRange (bounds grid) n, grid ! n]

-- All lights change at the same time, so the next grid is built from the current one
step :: Grid -> Grid
step grid = listArray (bounds grid) [rule (grid ! p) (neighborsOn grid p) | p <- range (bounds grid)]
  where
    rule on count = if on then count == 2 || count == 3 else count == 3

simulate :: Int -> Bool -> Grid -> Int
simulate turns stuckCorners start = length (filter id (elems final))
  where
    stuck = if stuckCorners then turnOnCorners else id
    final = iterate (stuck . step) (stuck start) !! turns

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- words <$> readFile path

    let rows = length fileContent
        cols = maximum (0 : map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (map (== '#') (concat fileContent)) :: Grid
        isExample = "example" `isInfixOf` path

    putStrLn ("Part 1 res: " ++ show (simulate (if isExample then 4 else 100) False grid))
    putStrLn ("Part 2 res: " ++ show (simulate (if isExample then 5 else 100) True grid))
