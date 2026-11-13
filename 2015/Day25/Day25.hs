import Data.Char (isDigit)
import System.Environment (getArgs)

nthCode :: Int -> Int
nthCode = go 20151125
  where
    go code 1 = code
    go code n = let next = code * 252533 `mod` 33554393 in next `seq` go next (n - 1)

main :: IO ()
main = do
    [path] <- getArgs
    [row, col] <- map read . filter (not . null) . map (filter isDigit) . words <$> readFile path

    -- Codes fill the grid by diagonals: (row, col) is on diagonal row + col - 1,
    -- and all the diagonals before it hold 1 + 2 + ... + (diagonal - 1) codes
    let diagonal = row + col - 1
        position = diagonal * (diagonal - 1) `div` 2 + col

    putStrLn ("Part 1 res: " ++ show (nthCode position))
    putStrLn ("Part 2 res: " ++ show (0 :: Int))
