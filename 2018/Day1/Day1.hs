import Data.Char (isSpace)
import qualified Data.IntSet as IntSet
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

readChange :: String -> Int
readChange ('+' : digits) = read digits
readChange text = read text

-- Keep going through the list until a frequency appears for the second time
firstRepeat :: [Int] -> Int
firstRepeat changes = go 0 (IntSet.singleton 0) (cycle changes)
  where
    go frequency seen (change : rest)
        | IntSet.member next seen = next
        | otherwise = go next (IntSet.insert next seen) rest
      where
        next = frequency + change

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let changes = map readChange (lines fileContent)
        part1Res = sum changes
        part2Res = firstRepeat changes

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
