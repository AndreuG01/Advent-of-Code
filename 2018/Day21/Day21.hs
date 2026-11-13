import Data.Bits ((.&.), (.|.))
import Data.Char (isSpace)
import qualified Data.IntSet as IntSet
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

nextValue :: Int -> Int -> Int -> Int
nextValue seed multiplier value = go (value .|. 65536) seed
  where
    go bits v
        | bits < 256 = v'
        | otherwise = go (bits `div` 256) v'
      where
        v' = (((v + (bits .&. 255)) .&. 16777215) * multiplier) .&. 16777215

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The program only stops when a generated number equals register 0, so the
    -- program is this same loop written directly, reading its two constants from
    -- the input (the first line is the #ip one)
    let programLines = lines fileContent
        seed = read (words (programLines !! 8) !! 1)
        multiplier = read (words (programLines !! 12) !! 2)
        next = nextValue seed multiplier

        -- Part 1: the first number generated stops the program soonest.
        -- Part 2: the numbers end up repeating, so the last new one takes the longest
        lastNew seen previous value
            | IntSet.member value seen = previous
            | otherwise = lastNew (IntSet.insert value seen) value (next value)
        part1Res = next 0
        part2Res = lastNew IntSet.empty 0 part1Res

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
