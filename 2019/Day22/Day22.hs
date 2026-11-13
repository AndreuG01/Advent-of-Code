import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.List (foldl', isPrefixOf)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

-- A shuffle moves the card at position p to (a * p + b) % size
shuffle :: [String] -> Integer -> (Integer, Integer)
shuffle techniques size = let (a, b) = foldl' apply (1, 0) techniques in (a `mod` size, b `mod` size)
  where
    apply (a, b) line
        | line == "deal into new stack" = (-a, -b - 1)
        | "cut" `isPrefixOf` line = (a, b - number line)
        | otherwise = (a * number line `mod` size, b * number line `mod` size)
    number line = read (last (words line))

-- Same as modular exponentiation: applying the shuffle to itself doubles it
repeatShuffle :: (Integer, Integer) -> Integer -> Integer -> (Integer, Integer)
repeatShuffle shuffled times size = go shuffled times (1, 0)
  where
    go _ 0 result = result
    go (a, b) remaining (resultA, resultB) =
        let result = if odd remaining then (resultA * a `mod` size, (resultB * a + b) `mod` size) else (resultA, resultB)
         in go (a * a `mod` size, (a * b + b) `mod` size) (remaining `div` 2) result

power :: Integer -> Integer -> Integer -> Integer
power _ 0 _ = 1
power base exponent size
    | odd exponent = base * power base (exponent - 1) size `mod` size
    | otherwise = let half = power base (exponent `div` 2) size in half * half `mod` size

main :: IO ()
main = do
    [path] <- getArgs
    techniques <- lines . strip <$> readFile path

    let (a, b) = shuffle techniques 10007
        part1Res = (a * 2019 + b) `mod` 10007

        -- Which card ends at position 2020: undo a * p + b.
        -- The size is prime, so a^(size - 2) is the inverse of a
        size = 119315717514047
        (bigA, bigB) = repeatShuffle (shuffle techniques size) 101741582076661 size
        part2Res = (2020 - bigB) * power bigA (size - 2) size `mod` size

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
