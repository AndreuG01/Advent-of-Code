import Data.Char (isSpace)
import Data.List (dropWhileEnd, tails)
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let entries = map read (lines fileContent) :: [Int]
        seen = Set.fromList entries

        -- For each entry, the one that completes 2020 is known: just check if it exists
        part1Res = last (0 : [a * (2020 - a) | a <- entries, Set.member (2020 - a) seen])
        part2Res = last (0 : [a * b * (2020 - a - b) | (a : rest) <- tails entries, b <- rest, Set.member (2020 - a - b) seen])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
