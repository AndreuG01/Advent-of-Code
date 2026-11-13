import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

modulus :: Int
modulus = 20201227

-- The card's loop size is how many times 7 has to be transformed to get its key.
-- The door's key is transformed the same number of times along the way
encryptionKey :: Int -> Int -> Int
encryptionKey cardKey doorKey = go 1 1
  where
    go value key
        | value == cardKey = key
        | otherwise = go (value * 7 `mod` modulus) (key * doorKey `mod` modulus)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [cardKey, doorKey] = map read (lines fileContent)
        part1Res = encryptionKey cardKey doorKey
        part2Res = 0 :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
