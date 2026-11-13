import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Control.Monad (forM_, replicateM_)
import Data.Array.ST (newListArray, readArray, runSTUArray, writeArray)
import Data.Array.Unboxed (UArray, elems, listArray, (!))

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

-- The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
-- With running sums, each block is a single subtraction
phase :: Int -> UArray Int Int -> UArray Int Int
phase size signal = listArray (0, size - 1) [abs (total i) `mod` 10 | i <- [0 .. size - 1]]
  where
    sums = listArray (0, size) (scanl (+) 0 (elems signal)) :: UArray Int Int
    total i =
        let block = i + 1
         in sum [sign * (sums ! min (start + block) size - sums ! start) | (start, sign) <- zip [i, i + 2 * block .. size - 1] (cycle [1, -1])]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let digits = map (read . pure) fileContent :: [Int]
        size = length digits
        signal = iterate (phase size) (listArray (0, size - 1) digits) !! 100
        part1Res = concatMap show (take 8 (elems signal))

        -- The message is in the second half of the signal. There the pattern is only
        -- zeros and then ones, so each digit is the sum of itself and all the next ones
        offset = read (take 7 fileContent) :: Int
        totalSize = size * 10000
        original = listArray (0, size - 1) digits :: UArray Int Int
        tailSize = totalSize - offset
        message = runSTUArray $ do
            tailDigits <- newListArray (0, tailSize - 1) [original ! ((offset + i) `mod` size) | i <- [0 .. tailSize - 1]]
            replicateM_ 100 $ forM_ [tailSize - 2, tailSize - 3 .. 0] $ \j -> do
                current <- readArray tailDigits j
                next <- readArray tailDigits (j + 1)
                writeArray tailDigits j ((current + next) `mod` 10)
            return tailDigits
        part2Res
            | totalSize `div` 2 <= offset && offset < totalSize = concatMap show (take 8 (elems message))
            | otherwise = "0"

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
