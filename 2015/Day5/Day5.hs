import Data.List (isInfixOf, tails)
import System.Environment (getArgs)

threeVowels :: String -> Bool
threeVowels string = length (filter (`elem` "aeiou") string) >= 3

repeatedChars :: String -> Bool
repeatedChars string = or (zipWith (==) string (drop 1 string))

substrings :: String -> Bool
substrings string = not (any (`isInfixOf` string) ["ab", "cd", "pq", "xy"])

-- A pair of letters that appears again later, without overlapping
twoGrams :: String -> Bool
twoGrams string = or [take 2 rest `isInfixOf` drop 2 rest | rest <- tails string, length (take 2 rest) == 2]

threeGrams :: String -> Bool
threeGrams string = or (zipWith (==) string (drop 2 string))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- words <$> readFile path

    let part1Res = length [string | string <- fileContent, threeVowels string, repeatedChars string, substrings string]
        part2Res = length [string | string <- fileContent, twoGrams string, threeGrams string]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
