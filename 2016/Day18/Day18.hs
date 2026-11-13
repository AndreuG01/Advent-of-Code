{-# LANGUAGE BangPatterns #-}

import Data.Bits (popCount, shiftL, shiftR, xor, (.&.))
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isInfixOf)
import System.Environment (getArgs)

safeTiles :: String -> Int -> Int
safeTiles firstRow numRows = go numRows start 0
  where
    width = length firstRow
    mask = (1 `shiftL` width) - 1 :: Integer
    -- Each row is a number with a 1 on every trap. All four rules of the puzzle
    -- say the same: a tile is a trap when its left and right tiles differ
    start = foldl' (\row tile -> row * 2 + (if tile == '^' then 1 else 0)) 0 firstRow
    go :: Int -> Integer -> Int -> Int
    go 0 _ !safe = safe
    go n !row !safe = go (n - 1) (((row `shiftL` 1) `xor` (row `shiftR` 1)) .&. mask) (safe + width - popCount row)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The example has fewer rows
    let part1Res = safeTiles fileContent (if "example" `isInfixOf` path then 10 else 40)
        part2Res = safeTiles fileContent 400000

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
