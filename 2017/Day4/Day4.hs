import Data.List (sort)
import qualified Data.Set as Set
import System.Environment (getArgs)

allDifferent :: [String] -> Bool
allDifferent passphrase = Set.size (Set.fromList passphrase) == length passphrase

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let passphrases = map words (lines fileContent)
        part1Res = length (filter allDifferent passphrases)
        -- Anagrams have the same letters once sorted
        part2Res = length (filter (allDifferent . map sort) passphrases)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
