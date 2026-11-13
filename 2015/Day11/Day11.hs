import Data.Char (isSpace)
import System.Environment (getArgs)

increasingStraight :: String -> Bool
increasingStraight string = or (zipWith3 (\a b c -> b == succ a && c == succ b) string (drop 1 string) (drop 2 string))

letters :: String -> Bool
letters = not . any (`elem` "iol")

twoGrams :: String -> Bool
twoGrams string = pairs string >= 2
  where
    pairs (a : b : rest)
        | a == b = 1 + pairs rest -- skip so the pairs can't overlap
        | otherwise = pairs (b : rest)
    pairs _ = 0 :: Int

isValid :: String -> Bool
isValid string = increasingStraight string && twoGrams string && letters string

-- The last letter changes first, so work on the reversed string
increment :: String -> String
increment = reverse . carry . reverse
  where
    carry ('z' : rest) = 'a' : carry rest -- wrap around and carry to the next letter on the left
    carry (char : rest) = succ char : rest
    carry [] = []

nextValid :: String -> String
nextValid string = valid
  where
    (valid : _) = filter isValid (drop 1 (iterate increment string))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . isSpace) <$> readFile path

    let part1Res = nextValid fileContent
        part2Res = nextValid part1Res

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
