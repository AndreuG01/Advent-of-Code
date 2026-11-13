import Data.List (tails, transpose)
import System.Environment (getArgs)

solve :: [(Int, Int)] -> Int -> [Int] -> [Int] -> Int
solve positions increase doubleRows doubleCols =
    sum
        [ abs (rowA - rowB) + abs (colA - colB) + len * increase -- Manhattan distance between the pair of galaxies
        | ((rowA, colA) : others) <- tails positions
        , (rowB, colB) <- others
        , let len = between doubleRows rowA rowB + between doubleCols colA colB
        ]
  where
    between values a b = length (filter (\value -> min a b <= value && value <= max a b) values)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    -- First, expand the input
    let doubleRows = [i | (i, line) <- zip [0 ..] fileContent, '#' `notElem` line]
        doubleCols = [j | (j, column) <- zip [0 ..] (transpose fileContent), '#' `notElem` column]

        -- Store positions where galaxies are included
        positions = [(i, j) | (i, line) <- zip [0 ..] fileContent, (j, c) <- zip [0 ..] line, c == '#']

    putStrLn ("Part 1 res: " ++ show (solve positions 1 doubleRows doubleCols))
    putStrLn ("Part 2 res: " ++ show (solve positions 999999 doubleRows doubleCols))
