import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, isPrefixOf, stripPrefix)
import System.Environment (getArgs)

-- A number of 1 to 3 digits at the start, and what comes after it
readNumber :: String -> Maybe (Int, String)
readNumber text
    | null digits = Nothing
    | otherwise = Just (read digits, drop (length digits) text)
  where
    digits = takeWhile isDigit (take 3 text)

-- mul(X,Y), where X and Y have 1 to 3 digits
mul :: String -> Maybe Int
mul text = do
    rest <- stripPrefix "mul(" text
    (num1, rest) <- readNumber rest
    rest <- stripPrefix "," rest
    (num2, rest) <- readNumber rest
    _ <- stripPrefix ")" rest
    return (num1 * num2)

scan :: Bool -> Int -> Int -> String -> (Int, Int)
scan _ part1 part2 [] = (part1, part2)
scan doOperation part1 part2 text@(_ : rest)
    | "do()" `isPrefixOf` text = scan True part1 part2 rest
    | "don't()" `isPrefixOf` text = scan False part1 part2 rest
    | Just product <- mul text =
        let part2' = if doOperation then part2 + product else part2
         in part1 `seq` part2' `seq` scan doOperation (part1 + product) part2' rest
    | otherwise = scan doOperation part1 part2 rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let (part1Res, part2Res) = scan True 0 0 fileContent

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
