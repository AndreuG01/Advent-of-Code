import Control.Monad (forM_, when)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, getElems, newArray, readArray, writeArray)
import Data.Array.Unboxed (UArray, bounds, listArray, (!))
import Data.Bits ((.&.), (.|.))
import System.Environment (getArgs)

type Direction = (Int, Int)

nextDirections :: Char -> Direction -> [Direction]
nextDirections tile direction@(rowDir, colDir) = case tile of
    '/' -> [(-colDir, -rowDir)]
    '\\' -> [(colDir, rowDir)]
    '|' | colDir /= 0 -> [(-1, 0), (1, 0)]
    '-' | rowDir /= 0 -> [(0, -1), (0, 1)]
    _ -> [direction]

-- Bit of a direction in the seen grid
directionBit :: Direction -> Int
directionBit (-1, _) = 1
directionBit (1, _) = 2
directionBit (_, -1) = 4
directionBit _ = 8

energized :: UArray (Int, Int) Char -> (Int, Int, Direction) -> Int
energized grid start = runST $ do
    let (_, (lastRow, lastCol)) = bounds grid
        numCols = lastCol + 1
    seen <- newArray (0, (lastRow + 1) * numCols - 1) 0 :: ST s (STUArray s Int Int)
    let walk [] = return ()
        walk ((row, col, direction) : beams)
            | row < 0 || row > lastRow || col < 0 || col > lastCol = walk beams
            | otherwise = do
                let bit = directionBit direction
                    key = row * numCols + col
                old <- readArray seen key
                if old .&. bit /= 0
                    then walk beams
                    else do
                        writeArray seen key (old .|. bit)
                        let newBeams = [(row + rowDir, col + colDir, newDirection) | newDirection@(rowDir, colDir) <- nextDirections (grid ! (row, col)) direction]
                        walk (newBeams ++ beams)
    walk [start]
    length . filter (/= 0) <$> getElems seen

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numCols = length (head fileContent)
        grid = listArray ((0, 0), (numRows - 1, numCols - 1)) (concat fileContent)

        part1Res = energized grid (0, 0, (0, 1))

        -- Part 2: the beam can enter from any edge tile, heading away from that edge
        starts =
            concat [[(row, 0, (0, 1)), (row, numCols - 1, (0, -1))] | row <- [0 .. numRows - 1]]
                ++ concat [[(0, col, (1, 0)), (numRows - 1, col, (-1, 0))] | col <- [0 .. numCols - 1]]
        part2Res = maximum (map (energized grid) starts)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
