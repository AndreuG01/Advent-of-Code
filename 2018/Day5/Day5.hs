import Data.Char (isSpace, ord, toLower)
import Data.List (dropWhileEnd, foldl', nub)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

react :: String -> Int
react = length . foldl' step []
  where
    -- Same letter, opposite case: their codes differ by exactly 32
    step (top : stack) unit | abs (ord top - ord unit) == 32 = stack
    step stack unit = unit : stack

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let part1Res = react fileContent
        part2Res = minimum [react (filter ((/= letter) . toLower) fileContent) | letter <- nub (map toLower fileContent)]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
