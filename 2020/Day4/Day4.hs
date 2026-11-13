import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, isPrefixOf)
import qualified Data.Map as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

required :: [String]
required = ["byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"]

isDigits :: String -> Bool
isDigits value = not (null value) && all isDigit value

validYear :: String -> Int -> Int -> Bool
validYear value low high = length value == 4 && isDigits value && low <= read value && read value <= high

validHeight :: String -> Bool
validHeight value
    | not (isDigits number) = False
    | unit == "cm" = 150 <= height && height <= 193
    | unit == "in" = 59 <= height && height <= 76
    | otherwise = False
  where
    (number, unit) = splitAt (length value - 2) value
    height = read number :: Int

validValues :: Map.Map String String -> Bool
validValues passport =
    validYear (passport Map.! "byr") 1920 2002
        && validYear (passport Map.! "iyr") 2010 2020
        && validYear (passport Map.! "eyr") 2020 2030
        && validHeight (passport Map.! "hgt")
        && length hair == 7 && head hair == '#' && all (`elem` "0123456789abcdef") (tail hair)
        && (passport Map.! "ecl") `elem` ["amb", "blu", "brn", "gry", "grn", "hzl", "oth"]
        && length pid == 9 && isDigits pid
  where
    hair = passport Map.! "hcl"
    pid = passport Map.! "pid"

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let passports = [Map.fromList [(key, drop 1 value) | field <- words block, let (key, value) = break (== ':') field] | block <- splitOn "\n\n" fileContent]
        complete = [passport | passport <- passports, all (`Map.member` passport) required]
        part1Res = length complete
        part2Res = length (filter validValues complete)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
