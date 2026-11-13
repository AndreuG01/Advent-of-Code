import Data.List (foldl')
import System.Environment (getArgs)

insertValue :: Int -> ([Int], Int) -> Int -> ([Int], Int)
insertValue steps (buffer, position) value = (front ++ value : back, newPosition)
  where
    newPosition = (position + steps) `mod` length buffer + 1
    (front, back) = splitAt newPosition buffer

-- Part 2: 0 never moves from the front, so only inserts at position 1 matter
-- and the buffer itself is not needed
afterZero :: Int -> Int
afterZero steps = go 1 0 0
  where
    go :: Int -> Int -> Int -> Int
    go !value !position !found
        | value > 50000000 = found
        | otherwise =
            let newPosition = (position + steps) `rem` value + 1
             in go (value + 1) newPosition (if newPosition == 1 then value else found)

main :: IO ()
main = do
    [path] <- getArgs
    steps <- read <$> readFile path

    let (buffer, position) = foldl' (insertValue steps) ([0], 0) [1 .. 2017]
        part1Res = buffer !! ((position + 1) `mod` length buffer)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show (afterZero steps))
