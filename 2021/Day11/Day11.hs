import Control.Monad (foldM, forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, getElems, newArray, newListArray, readArray, writeArray)
import System.Environment (getArgs)

sizeMatrix :: Int
sizeMatrix = 10

type Grid s a = STUArray s (Int, Int) a

flash :: Grid s Int -> Grid s Bool -> Int -> Int -> Int -> ST s Int
flash values flashed row column flashes
    | row < 0 || row >= sizeMatrix || column < 0 || column >= sizeMatrix = return flashes
    | otherwise = do
        value <- (+ 1) <$> readArray values (row, column)
        writeArray values (row, column) value
        alreadyFlashed <- readArray flashed (row, column)
        if alreadyFlashed
            then writeArray values (row, column) 0 >> return flashes
            else
                if value > 9
                    then do
                        writeArray flashed (row, column) True
                        let neighbors = [(i, j) | i <- [row + 1, row - 1, row], j <- [column, column + 1, column - 1], i /= row || j /= column]
                        total <- foldM (\acc (i, j) -> flash values flashed i j acc) (flashes + 1) neighbors
                        writeArray values (row, column) 0
                        return total
                    else return flashes

step :: Grid s Int -> ST s Int
step values = do
    flashed <- newArray ((0, 0), (sizeMatrix - 1, sizeMatrix - 1)) False
    let cells = [(row, column) | row <- [0 .. sizeMatrix - 1], column <- [0 .. sizeMatrix - 1]]
    -- First, we increase the energy value by 1
    forM_ cells $ \cell -> readArray values cell >>= writeArray values cell . (+ 1)
    -- We look for flashed octopus
    foldM
        ( \flashes (row, column) -> do
            value <- readArray values (row, column)
            if value > 9 then (flashes +) <$> flash values flashed row column 0 else return flashes
        )
        0
        cells

simulate :: [Int] -> (Int, Int)
simulate initial = runST $ do
    values <- newListArray ((0, 0), (sizeMatrix - 1, sizeMatrix - 1)) initial
    -- All the octopuses are at 0 when they flash at the same time
    let loop part1Res part2Res = do
            awake <- any (/= 0) <$> getElems values
            if not awake
                then return (part1Res, part2Res)
                else do
                    flashes <- step values
                    let steps = part2Res + 1
                    loop (if steps <= 100 then part1Res + flashes else part1Res) steps
    loop 0 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let (part1Res, part2Res) = simulate [read [char] | char <- concat fileContent]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
