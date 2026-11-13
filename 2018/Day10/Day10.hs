import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, intercalate)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every number in the text, with its sign
numbers :: String -> [Int]
numbers [] = []
numbers ('-' : rest@(c : _)) | isDigit c = let (digits, after) = span isDigit rest in negate (read digits) : numbers after
numbers text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : numbers after
    | otherwise = numbers rest

-- Each letter is 6 wide and 10 tall, one row after the other
font :: Map.Map String Char
font =
    Map.fromList
        [ ("..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#", 'A')
        , ("#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.", 'B')
        , (".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.", 'C')
        , ("###### #..... #..... #..... #####. #..... #..... #..... #..... ######", 'E')
        , ("###### #..... #..... #..... #####. #..... #..... #..... #..... #.....", 'F')
        , (".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#", 'G')
        , ("#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#", 'H')
        , ("...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..", 'J')
        , ("#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#", 'K')
        , ("#..... #..... #..... #..... #..... #..... #..... #..... #..... ######", 'L')
        , ("#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#", 'N')
        , ("#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....", 'P')
        , ("#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#", 'R')
        , ("#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#", 'X')
        , ("###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######", 'Z')
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "position=< 9,  1> velocity=< 0,  2>"
    let points = map numbers (lines fileContent)
        heightAt second = let ys = [y + vy * second | [_, y, _, vy] <- points] in maximum ys - minimum ys

        -- The points come together and then spread again: the message is at the smallest height
        second = until (\s -> heightAt (s + 1) >= heightAt s) (+ 1) 0
        part2Res = second

        stars = Set.fromList [(x + vx * second, y + vy * second) | [x, y, vx, vy] <- points]
        minX = minimum (map fst (Set.toList stars))
        maxX = maximum (map fst (Set.toList stars))
        minY = minimum (map snd (Set.toList stars))
        maxY = maximum (map snd (Set.toList stars))

        -- Letters are 6 wide with 2 columns between them
        letter left =
            let rows = [[if Set.member (x, y) stars then '#' else '.' | x <- [left .. left + 5]] | y <- [minY .. maxY]]
             in Map.findWithDefault '?' (intercalate " " rows) font
        part1Res = map letter [minX, minX + 8 .. maxX]

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
