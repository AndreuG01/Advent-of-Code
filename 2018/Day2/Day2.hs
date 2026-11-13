import Data.Char (isSpace)
import Data.List (dropWhileEnd, group, sort)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

commonLetters :: String -> String -> String
commonLetters a b = [x | (x, y) <- zip a b, x == y]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let boxIds = lines fileContent
        counts boxId = map length (group (sort boxId))
        twos = length [boxId | boxId <- boxIds, 2 `elem` counts boxId]
        threes = length [boxId | boxId <- boxIds, 3 `elem` counts boxId]
        part1Res = twos * threes

        -- Two ids that differ in exactly one position
        candidates =
            [ common
            | (i, a) <- zip [1 ..] boxIds
            , b <- drop i boxIds
            , let common = commonLetters a b
            , length common == length a - 1
            ]
        part2Res = case candidates of
            (common : _) -> common
            [] -> "0"

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
