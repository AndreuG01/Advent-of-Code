import Data.Array.Unboxed (UArray, bounds, listArray, (!))
import qualified Data.IntSet as IntSet
import Data.List (isInfixOf)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Pos = (Int, Int)

directions :: [Pos]
directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]

-- Positions packed in one number for the sets
offset :: Int
offset = 2 ^ (20 :: Int)

pack :: Pos -> Int
pack (row, col) = (row + offset) * 2 * offset + (col + offset)

unpack :: Int -> Pos
unpack key = (key `div` (2 * offset) - offset, key `mod` (2 * offset) - offset)

-- The map repeats forever, and the frontier grows in a regular way: the plots
-- reachable every two map widths follow a quadratic. Walks until the second
-- differences settle, then extends the sequence up to the target. The grid is
-- like a chessboard, so a new frontier only needs the previous one to know what
-- was already visited
infiniteCounts :: UArray Pos Char -> Pos -> Int -> Int
infiniteCounts grid start target = go 0 IntSet.empty (IntSet.singleton (pack start)) (1, 0) []
  where
    (_, (lastRow, lastCol)) = bounds grid
    numRows = lastRow + 1
    numCols = lastCol + 1
    period = 2 * numRows
    remainder = target `mod` period
    -- reached: plots first reached at an even and at an odd number of steps
    go step previous frontier reached values
        | step `mod` period == remainder && step == target = current
        | step `mod` period == remainder && settled = extended
        | otherwise = expand (if step `mod` period == remainder then newValues else values)
      where
        current = if even step then fst reached else snd reached
        newValues = values ++ [current]
        firstDiffs = zipWith (-) (tail newValues) newValues
        secondDiffs = zipWith (-) (tail firstDiffs) firstDiffs
        settled = length newValues >= 5 && all (== last secondDiffs) (take 3 (reverse secondDiffs))
        remaining = (target - step) `div` period
        extended = current + remaining * last firstDiffs + last secondDiffs * remaining * (remaining + 1) `div` 2
        expand currentValues =
            let candidates = IntSet.fromList [pack (row + rowDir, col + colDir) | key <- IntSet.toList frontier, let (row, col) = unpack key, (rowDir, colDir) <- directions, grid ! ((row + rowDir) `mod` numRows, (col + colDir) `mod` numCols) /= '#']
                newFrontier = IntSet.difference candidates previous
                newStep = step + 1
                newReached = if even newStep then (fst reached + IntSet.size newFrontier, snd reached) else (fst reached, snd reached + IntSet.size newFrontier)
             in go newStep frontier newFrontier newReached currentValues

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numCols = length (head fileContent)
        grid = listArray ((0, 0), (numRows - 1, numCols - 1)) (concat fileContent) :: UArray Pos Char
        start = head [(i, j) | (i, line) <- zip [0 ..] fileContent, (j, 'S') <- zip [0 ..] line]

        -- The example asks for 6 steps instead of 64
        example = "example" `isInfixOf` path
        steps = if example then 6 else 64

        inside (row, col) = row >= 0 && row < numRows && col >= 0 && col < numCols
        stepOnce reachable = Set.fromList [next | (row, col) <- Set.toList reachable, (rowDir, colDir) <- directions, let next = (row + rowDir, col + colDir), inside next, grid ! next /= '#']
        part1Res = Set.size (iterate stepOnce (Set.singleton start) !! steps)

        -- The example gives the result for 5000 steps
        part2Res = infiniteCounts grid start (if example then 5000 else 26501365)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
