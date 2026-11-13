import Control.Monad (forM_, when)
import Control.Monad.ST (ST)
import Data.Array.ST (STUArray, newArray, readArray, runSTUArray, writeArray)
import Data.Array.Unboxed (UArray, elems)
import Data.Bits (xor)
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

prune :: Int
prune = 16777216

nextSecret :: Int -> Int
nextSecret secret0 = secret3
  where
    secret1 = (secret0 `xor` (secret0 * 64)) `mod` prune
    secret2 = (secret1 `xor` (secret1 `div` 32)) `mod` prune
    secret3 = (secret2 `xor` (secret2 * 2048)) `mod` prune

sequences :: Int
sequences = 19 * 19 * 19 * 19

-- The price is the last digit of each secret. For every buyer note the price
-- the first time each sequence of four changes appears (that is when the
-- monkey would sell), and add it to that sequence's total. Each change is
-- between -9 and 9, so a sequence fits in a number in base 19.
bananas :: [Int] -> UArray Int Int
bananas secrets = runSTUArray $ do
    totals <- newArray (0, sequences - 1) 0
    seen <- newArray (0, sequences - 1) (-1) :: ST s (STUArray s Int Int)
    forM_ (zip [0 ..] secrets) $ \(buyer, first) -> do
        let loop i secret sequence
                | i > 2000 = return ()
                | otherwise = do
                    let next = nextSecret secret
                        change = next `mod` 10 - secret `mod` 10
                        sequence' = (sequence * 19 + change + 9) `mod` sequences
                    when (i >= 4) $ do
                        lastBuyer <- readArray seen sequence'
                        when (lastBuyer /= buyer) $ do
                            writeArray seen sequence' buyer
                            total <- readArray totals sequence'
                            writeArray totals sequence' (total + next `mod` 10)
                    loop (i + 1 :: Int) next sequence'
        loop 1 first 0
    return totals

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let secrets = map read fileContent
        part1Res = sum [iterate nextSecret secret !! 2000 | secret <- secrets]
        part2Res = maximum (elems (bananas secrets))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
