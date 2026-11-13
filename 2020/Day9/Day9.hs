import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

isSumOfTwo :: Int -> [Int] -> Bool
isSumOfTwo target previous = any (\val -> Set.member (target - val) seen && target - val /= val) previous
  where
    seen = Set.fromList previous

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let numberList = map read (lines fileContent) :: [Int]
        size = length numberList
        numbers = listArray (0, size - 1) numberList
        preamble = if size < 100 then 5 else 25 -- the example uses a shorter preamble

        part1Res = head ([numbers ! i | i <- [preamble .. size - 1], not (isSumOfTwo (numbers ! i) [numbers ! j | j <- [i - preamble .. i - 1]])] ++ [0])

        -- Part 2: all numbers are positive, so a window that grows on the right
        -- when the sum is short and shrinks on the left when it is too big finds the range
        shrink start total
            | total > part1Res = shrink (start + 1) (total - numbers ! start)
            | otherwise = (start, total)
        findRange start end total
            | end == size = 0
            | newTotal == part1Res && end > newStart = minimum window + maximum window
            | otherwise = findRange newStart (end + 1) newTotal
          where
            (newStart, newTotal) = shrink start (total + numbers ! end)
            window = [numbers ! i | i <- [newStart .. end]]
        part2Res = findRange 0 0 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
