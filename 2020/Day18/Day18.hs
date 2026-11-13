import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Evaluates up to the closing parenthesis.
-- Returns the value and the tokens after it.
-- With additionFirst, the sums are kept in value and multiplied at the end
evaluate :: Bool -> [String] -> (Int, [String])
evaluate additionFirst tokens = go 1 first rest
  where
    (first, rest) = operand additionFirst tokens
    go product value (operation : more)
        | operation /= ")" =
            let (right, after) = operand additionFirst more
             in if operation == "+"
                    then go product (value + right) after
                    else
                        if additionFirst
                            then go (product * value) right after
                            else go product (value * right) after
    go product value remaining = (product * value, remaining)

operand :: Bool -> [String] -> (Int, [String])
operand additionFirst ("(" : rest) = let (value, after) = evaluate additionFirst rest in (value, drop 1 after) -- skip the ")"
operand _ (number : rest) = (read number, rest)
operand _ [] = (0, [])

tokens :: String -> [String]
tokens = words . concatMap spaced
  where
    spaced '(' = "( "
    spaced ')' = " )"
    spaced char = [char]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let part1Res = sum [fst (evaluate False (tokens line)) | line <- lines fileContent]
        part2Res = sum [fst (evaluate True (tokens line)) | line <- lines fileContent]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
