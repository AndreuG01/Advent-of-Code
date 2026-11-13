import Data.Array
import Data.Char (isDigit)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

isPart :: Char -> Bool
isPart c = c /= '.' && not (isDigit c)

-- (start column, end column, value) of every number in a row
rowNumbers :: [(Int, Char)] -> [(Int, Int, Int)]
rowNumbers cells = case dropWhile (not . isDigit . snd) cells of
    [] -> []
    rest ->
        let (number, after) = span (isDigit . snd) rest
         in (fst (head number), fst (last number), read (map snd number)) : rowNumbers after

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numCols = length (head fileContent)
        grid = listArray ((0, 0), (numRows - 1, numCols - 1)) (concat fileContent)

        -- Every number, with the cells around it
        numbers =
            [ (num, around)
            | (i, line) <- zip [0 ..] fileContent
            , (start, end, num) <- rowNumbers (zip [0 ..] line)
            , let around =
                    [ (row, col)
                    | row <- [i - 1 .. i + 1]
                    , col <- [start - 1 .. end + 1]
                    , row >= 0 && row < numRows && col >= 0 && col < numCols
                    , not (row == i && col >= start && col <= end)
                    ]
            ]

        part1Res = sum [num | (num, around) <- numbers, any (isPart . (grid !)) around]

        gearInfo = Map.fromListWith (++) [(cell, [num]) | (num, around) <- numbers, cell <- around, grid ! cell == '*']
        part2Res = sum [a * b | [a, b] <- Map.elems gearInfo]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
