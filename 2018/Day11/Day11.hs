{-# LANGUAGE BangPatterns #-}

import Data.Array
import Data.Array.Unboxed (UArray)
import qualified Data.Array.Unboxed as U
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

size :: Int
size = 300

powerLevel :: Int -> Int -> Int -> Int
powerLevel serial x y =
    let rackId = x + 10
        power = (rackId * y + serial) * rackId
     in (power `div` 100) `mod` 10 - 5

-- sums ! (y, x) = total power of the rectangle from (1, 1) to (x, y), so that the
-- total of any square takes four lookups
partialSums :: Int -> UArray (Int, Int) Int
partialSums serial = U.listArray bounds' (elems sums)
  where
    bounds' = ((0, 0), (size, size))
    sums = listArray bounds' [cell y x | (y, x) <- range bounds'] :: Array (Int, Int) Int
    cell 0 _ = 0
    cell _ 0 = 0
    cell y x = powerLevel serial x y + sums ! (y - 1, x) + sums ! (y, x - 1) - sums ! (y - 1, x - 1)

-- (total, x, y) of the best square of that size, the first in reading order if tied
bestSquare :: UArray (Int, Int) Int -> Int -> (Int, Int, Int)
bestSquare sums square = foldl' better (-1000000000, 0, 0) [(y, x) | y <- [1 .. size - square + 1], x <- [1 .. size - square + 1]]
  where
    better best@(!bestTotal, _, _) (y, x)
        | total > bestTotal = (total, x, y)
        | otherwise = best
      where
        total = sums U.! (y + square - 1, x + square - 1) - sums U.! (y - 1, x + square - 1)
              - sums U.! (y + square - 1, x - 1) + sums U.! (y - 1, x - 1)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let sums = partialSums (read fileContent)
        (_, x, y) = bestSquare sums 3
        part1Res = show x ++ "," ++ show y

        pickBest best@(bestTotal, _) square =
            let (total, bx, by) = bestSquare sums square
             in if total > bestTotal then (total, show bx ++ "," ++ show by ++ "," ++ show square) else best
        (_, part2Res) = foldl' pickBest (-1000000000, "0") [1 .. size]

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
