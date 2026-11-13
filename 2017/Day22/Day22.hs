import Data.Bits (shiftL, (.|.))
import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

-- One number per node, so IntMap and IntSet can hold them
nodeKey :: Int -> Int -> Int
nodeKey row col = (row + 2 ^ (30 :: Int)) `shiftL` 31 .|. (col + 2 ^ (30 :: Int))

burstsPart1 :: IntSet.IntSet -> Int -> Int -> Int
burstsPart1 start startRow startCol = go 0 start startRow startCol (-1) 0 0
  where
    go :: Int -> IntSet.IntSet -> Int -> Int -> Int -> Int -> Int -> Int
    go !bursts !infected !row !col !dRow !dCol !count
        | bursts == 10000 = count
        | key `IntSet.member` infected = -- right
            let (newDRow, newDCol) = (dCol, -dRow)
             in go (bursts + 1) (IntSet.delete key infected) (row + newDRow) (col + newDCol) newDRow newDCol count
        | otherwise = -- left
            let (newDRow, newDCol) = (-dCol, dRow)
             in go (bursts + 1) (IntSet.insert key infected) (row + newDRow) (col + newDCol) newDRow newDCol (count + 1)
      where
        key = nodeKey row col

-- Part 2: nodes go clean (0) -> weakened (1) -> infected (2) -> flagged (3) -> clean
burstsPart2 :: IntMap.IntMap Int -> Int -> Int -> Int
burstsPart2 start startRow startCol = go 0 start startRow startCol (-1) 0 0
  where
    go :: Int -> IntMap.IntMap Int -> Int -> Int -> Int -> Int -> Int -> Int
    go !bursts !nodes !row !col !dRow !dCol !count
        | bursts == 10000000 = count
        | otherwise =
            go (bursts + 1) (IntMap.insert key ((state + 1) `mod` 4) nodes) (row + newDRow) (col + newDCol) newDRow newDCol newCount
      where
        key = nodeKey row col
        state = IntMap.findWithDefault 0 key nodes
        (newDRow, newDCol, newCount) = case state of
            0 -> (-dCol, dRow, count) -- left
            2 -> (dCol, -dRow, count) -- right
            3 -> (-dRow, -dCol, count) -- back
            _ -> (dRow, dCol, count + 1) -- a weakened node becomes infected

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let rows = lines fileContent
        (startRow, startCol) = (length rows `div` 2, length (head rows) `div` 2)
        infected = [nodeKey row col | (row, line) <- zip [0 ..] rows, (col, '#') <- zip [0 ..] line]
        part1Res = burstsPart1 (IntSet.fromList infected) startRow startCol
        part2Res = burstsPart2 (IntMap.fromList [(key, 2) | key <- infected]) startRow startCol

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
