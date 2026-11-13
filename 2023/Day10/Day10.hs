import Data.Array
import System.Environment (getArgs)

type Pos = (Int, Int)

-- The (row, column) movements of each pipe
pipeEnds :: Char -> [Pos]
pipeEnds '|' = [(-1, 0), (1, 0)]
pipeEnds '-' = [(0, -1), (0, 1)]
pipeEnds 'L' = [(-1, 0), (0, 1)]
pipeEnds 'J' = [(-1, 0), (0, -1)]
pipeEnds '7' = [(1, 0), (0, -1)]
pipeEnds 'F' = [(1, 0), (0, 1)]
pipeEnds _ = []

add :: Pos -> Pos -> Pos
add (row, col) (rowDir, colDir) = (row + rowDir, col + colDir)

opposite :: Pos -> Pos
opposite (row, col) = (-row, -col)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numCols = length (head fileContent)
        grid = listArray ((0, 0), (numRows - 1, numCols - 1)) (concat fileContent)
        start = head [pos | (pos, tile) <- assocs grid, tile == 'S']

        -- A neighbour is part of the loop if one of its ends points back to S
        direction =
            head
                [ candidate
                | candidate <- [(-1, 0), (1, 0), (0, -1), (0, 1)]
                , let next = add start candidate
                , inRange (bounds grid) next
                , opposite candidate `elem` pipeEnds (grid ! next)
                ]

        -- Walk the loop until we are back at S, leaving every pipe through the end
        -- we did not come from
        walk pos dir
            | pos == start = []
            | otherwise =
                let ends = pipeEnds (grid ! pos)
                    newDir = if head ends == opposite dir then ends !! 1 else head ends
                 in pos : walk (add pos newDir) newDir
        pathLoop = start : walk (add start direction) direction

        len = length pathLoop
        part1Res = len `div` 2

        -- Shoelace formula for the area of the loop, and Pick's theorem to go from the
        -- area to the number of tiles inside it
        area = abs (sum (zipWith (\(rowA, colA) (rowB, colB) -> rowA * colB - rowB * colA) pathLoop (tail pathLoop ++ [start])))
        part2Res = area `div` 2 - len `div` 2 + 1

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
