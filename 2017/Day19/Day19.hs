import Data.Array (Array, bounds, listArray, (!))
import Data.Char (isAlpha)
import Data.List (elemIndex)
import Data.Maybe (fromJust)
import System.Environment (getArgs)

type Diagram = Array Int String

tile :: Diagram -> Int -> Int -> Char
tile diagram row col
    | row >= 0 && row <= snd (bounds diagram) && col >= 0 && col < length line = line !! col
    | otherwise = ' '
  where
    line = diagram ! row

-- Returns the letters seen and the steps taken
follow :: Diagram -> Int -> Int -> Int -> Int -> String -> Int -> (String, Int)
follow diagram row col dRow dCol letters !steps
    | current == ' ' = (reverse letters, steps)
    | isAlpha current = continue dRow dCol (current : letters)
    -- Turn left or right, whichever side has a line
    | current == '+' && tile diagram (row + dCol) (col + dRow) /= ' ' = continue dCol dRow letters
    | current == '+' = continue (-dCol) (-dRow) letters
    | otherwise = continue dRow dCol letters
  where
    current = tile diagram row col
    continue newDRow newDCol newLetters =
        follow diagram (row + newDRow) (col + newDCol) newDRow newDCol newLetters (steps + 1)

main :: IO ()
main = do
    [path] <- getArgs
    -- No stripping here: the spaces at the start of the first line matter
    rows <- lines <$> readFile path

    let diagram = listArray (0, length rows - 1) rows
        (part1Res, part2Res) = follow diagram 0 (fromJust (elemIndex '|' (head rows))) 1 0 "" 0

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
