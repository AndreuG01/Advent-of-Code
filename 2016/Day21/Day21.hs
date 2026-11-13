import Data.Char (isSpace)
import Data.List (dropWhileEnd, elemIndex, find, isInfixOf)
import Data.Maybe (fromJust)
import System.Environment (getArgs)

rotateLeft :: String -> Int -> String
rotateLeft chars steps = let n = steps `mod` length chars in drop n chars ++ take n chars

rotateOnLetter :: String -> Char -> String
rotateOnLetter chars letter = rotateLeft chars (negate steps)
  where
    index = fromJust (elemIndex letter chars)
    steps = 1 + index + (if index >= 4 then 1 else 0)

swapPositions :: Int -> Int -> String -> String
swapPositions x y chars = [pick i char | (i, char) <- zip [0 ..] chars]
  where
    pick i char
        | i == x = chars !! y
        | i == y = chars !! x
        | otherwise = char

move :: Int -> Int -> String -> String
move from to chars = let rest = take from chars ++ drop (from + 1) chars in take to rest ++ [chars !! from] ++ drop to rest

apply :: String -> [String] -> String
apply chars operation = case operation of
    ["swap", "position", x, _, _, y] -> swapPositions (read x) (read y) chars
    ["swap", _, [x], _, _, [y]] -> swapPositions (fromJust (elemIndex x chars)) (fromJust (elemIndex y chars)) chars
    ["rotate", "based", _, _, _, _, [letter]] -> rotateOnLetter chars letter
    ["rotate", direction, steps, _] -> rotateLeft chars (if direction == "left" then read steps else negate (read steps))
    ["reverse", _, x, _, y] ->
        let (before, rest) = splitAt (read x) chars
            (middle, after) = splitAt (read y - read x + 1) rest
         in before ++ reverse middle ++ after
    [_, _, x, _, _, y] -> move (read x) (read y) chars -- move
    _ -> chars

undo :: String -> [String] -> String
undo chars operation = case operation of
    -- No direct inverse: look for the rotation that would have given this
    ["rotate", "based", _, _, _, _, [letter]] ->
        case find (\candidate -> rotateOnLetter candidate letter == chars) [rotateLeft chars steps | steps <- [0 .. length chars - 1]] of
            Just candidate -> candidate
            Nothing -> apply chars operation
    ["rotate", direction, steps, _] -> rotateLeft chars (if direction == "left" then negate (read steps) else read steps)
    ["move", _, x, _, _, y] -> move (read y) (read x) chars
    _ -> apply chars operation -- swaps and reversals undo themselves

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The example scrambles a shorter password
    let isExample = "example" `isInfixOf` path
        password = if isExample then "abcde" else "abcdefgh"
        scrambled = if isExample then "decab" else "fbgdceah"
        operations = map words (lines fileContent)
        part1Res = foldl apply password operations
        part2Res = foldl undo scrambled (reverse operations)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
