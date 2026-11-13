import Control.Monad (foldM, forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, newArray, readArray, writeArray)
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as M
import System.Environment (getArgs)

type Pos = (Int, Int)

readValues :: String -> [Int]
readValues = map read . words . map (\char -> if isDigit char || char == '-' then char else ' ')

gridLines :: Int -> Int -> [Pos] -> [String]
gridLines numRows numCols positions = [concat [cell (x, y) | y <- [0 .. numCols - 1]] | x <- [0 .. numRows - 1]]
  where
    posDict = M.fromListWith (+) [(pos, 1 :: Int) | pos <- positions]
    cell pos = maybe "." show (M.lookup pos posDict)

part1 :: Int -> Int -> [Pos] -> Int
part1 numRows numCols finalPositions = first * second * third * fourth
  where
    count test = length (filter test finalPositions)
    first = count (\(x, y) -> x < numRows `div` 2 && y < numCols `div` 2)
    second = count (\(x, y) -> x > numRows `div` 2 && y < numCols `div` 2)
    third = count (\(x, y) -> x < numRows `div` 2 && y > numCols `div` 2)
    fourth = count (\(x, y) -> x > numRows `div` 2 && y > numCols `div` 2)

getConnectedComponents :: Int -> Int -> [Pos] -> Int
getConnectedComponents numRows numCols positions = runST $ do
    grid <- newArray (0, numRows * numCols - 1) 0 :: ST s (STUArray s Int Int)
    forM_ positions $ \(r, c) -> writeArray grid (r * numCols + c) 1
    -- Visited cells are marked with a 2
    let flood [] = return ()
        flood ((r, c) : stack) = do
            next <-
                foldM
                    ( \found (nr, nc) ->
                        if nr < 0 || nr >= numRows || nc < 0 || nc >= numCols
                            then return found
                            else do
                                value <- readArray grid (nr * numCols + nc)
                                if value /= 1
                                    then return found
                                    else writeArray grid (nr * numCols + nc) 2 >> return ((nr, nc) : found)
                    )
                    []
                    [(r - 1, c), (r + 1, c), (r, c - 1), (r, c + 1)]
            flood (next ++ stack)
    foldM
        ( \count (r, c) -> do
            value <- readArray grid (r * numCols + c)
            if value /= 1
                then return count
                else writeArray grid (r * numCols + c) 2 >> flood [(r, c)] >> return (count + 1)
        )
        0
        positions

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let robots = [((x, y), (vx, vy)) | line <- fileContent, let [y, x, vy, vx] = readValues line]
        numRows = maximum [x + 1 | ((x, _), _) <- robots]
        numCols = maximum [y + 1 | ((_, y), _) <- robots]
        positionsAt step = [((x + vx * step) `mod` numRows, (y + vy * step) `mod` numCols) | ((x, y), (vx, vy)) <- robots]

        numSteps = 10000
        -- 300 found by trial and error
        found = [step | step <- [1 .. numSteps], getConnectedComponents numRows numCols (positionsAt step) <= 300]
        part2Res = case found of
            step : _ -> step
            [] -> 0
        -- Part 1 is only worked out if the search gets to step 100
        part1Res = if part2Res == 0 || part2Res >= 100 then part1 numRows numCols (positionsAt 100) else 0
        part2Positions = if part2Res > 0 then positionsAt part2Res else []

    putStrLn ("Part 1 res: " ++ show part1Res)
    mapM_ putStrLn (gridLines numRows numCols part2Positions)
    putStrLn ("Part 2 res: " ++ show part2Res)
