import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Char

-- The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
wordAt :: Grid -> (Int, Int) -> (Int, Int) -> Int -> String
wordAt content (i, j) (di, dj) len
    | all (inRange (bounds content)) cells = map (content !) cells
    | otherwise = ""
  where
    cells = [(i + di * tmp, j + dj * tmp) | tmp <- [0 .. len - 1]]

part1 :: Grid -> Int
part1 content =
    length
        [ ()
        | cell <- indices content
        , direction <- [(0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1)]
        , wordAt content cell direction 4 == "XMAS"
        ]

part2 :: Grid -> Int
part2 content =
    length
        [ ()
        | (i, j) <- indices content
        , -- Both diagonals through the middle A have to read MAS or SAM
        let first = wordAt content (i - 1, j - 1) (1, 1) 3
        , let second = wordAt content (i - 1, j + 1) (1, -1) 3
        , first `elem` ["MAS", "SAM"] && second `elem` ["MAS", "SAM"]
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        content = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid

    putStrLn ("Part 1 res: " ++ show (part1 content))
    putStrLn ("Part 2 res: " ++ show (part2 content))
