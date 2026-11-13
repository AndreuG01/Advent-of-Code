import Data.List (foldl', sort)
import Data.Maybe (fromJust)
import System.Environment (getArgs)

closingCharacters :: [(Char, Char)]
closingCharacters = [('[', ']'), ('(', ')'), ('<', '>'), ('{', '}')]

corruptedScore :: Char -> Int
corruptedScore char = fromJust (lookup char [(')', 3), (']', 57), ('}', 1197), ('>', 25137)])

closingScore :: Char -> Int
closingScore char = fromJust (lookup char [(')', 1), (']', 2), ('}', 3), ('>', 4)])

-- Left with the score of a corrupted line, or Right with the chunks left open
checkLine :: String -> [Char] -> Either Int [Char]
checkLine [] stack = Right stack
checkLine (char : rest) stack
    -- If the character is not a closing character, push it to the stack
    | Just _ <- lookup char closingCharacters = checkLine rest (char : stack)
    | top : others <- stack, lookup top closingCharacters == Just char = checkLine rest others
    -- The top character does not close the chunk
    | otherwise = Left (corruptedScore char)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let results = [checkLine line [] | line <- fileContent]
        part1Res = sum [score | Left score <- results]
        scoreList = sort [foldl' (\total char -> total * 5 + closingScore (fromJust (lookup char closingCharacters))) 0 stack | Right stack <- results]
        part2Res = scoreList !! (length scoreList `div` 2)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
