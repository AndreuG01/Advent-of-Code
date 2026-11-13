import Control.Monad (forM_)
import Control.Monad.ST
import Data.Array.ST
import Data.Array.Unboxed
import System.Environment (getArgs)

groveCoordinates :: UArray Int Int -> Int -> Int -> Int
groveCoordinates numbers key rounds = sum [numbers ! (order ! ((zeroPosition + offset) `mod` n)) * key | offset <- [1000, 2000, 3000]]
  where
    n = rangeSize (bounds numbers)
    zeroPosition = head [p | p <- [0 .. n - 1], numbers ! (order ! p) == 0]

    -- Numbers repeat, so what moves around are their original positions
    order :: UArray Int Int
    order = runSTUArray $ do
        positions <- newListArray (0, n - 1) [0 .. n - 1]
        forM_ [1 .. rounds] $ \_ ->
            forM_ [0 .. n - 1] $ \i -> do
                let find p = do
                        value <- readArray positions p
                        if value == i then return p else find (p + 1)
                position <- find 0
                -- Take it out, then put it back at its new place
                forM_ [position .. n - 2] $ \k -> readArray positions (k + 1) >>= writeArray positions k
                let target = (position + numbers ! i * key) `mod` (n - 1)
                forM_ [n - 2, n - 3 .. target] $ \k -> readArray positions k >>= writeArray positions (k + 1)
                writeArray positions target i
        return positions

main :: IO ()
main = do
    [path] <- getArgs
    values <- map read . words <$> readFile path

    let numbers = listArray (0, length values - 1) values
        part1Res = groveCoordinates numbers 1 1
        part2Res = groveCoordinates numbers 811589153 10

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
