{-# LANGUAGE BangPatterns #-}

import Control.Monad (forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.Base (unsafeRead, unsafeWrite)
import Data.Array.ST (STUArray, newArray)
import Data.Char (isSpace)
import Data.Int (Int32)
import Data.List (dropWhileEnd, isPrefixOf)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

numberSpoken :: [Int] -> Int -> Int
numberSpoken numbers turns = runST $ do
    -- lastTurn[n] = the last turn n was spoken, without the most recent number.
    -- A number can't be higher than the turns, so an array is faster than a map
    lastTurn <- newArray (0, max turns (maximum numbers + 1) - 1) 0 :: ST s (STUArray s Int Int32)
    forM_ (zip [1 ..] (init numbers)) $ \(i, val) -> unsafeWrite lastTurn val i
    let loop !turn !lastNumber
            | turn == turns = return lastNumber
            | otherwise = do
                previous <- unsafeRead lastTurn lastNumber
                unsafeWrite lastTurn lastNumber (fromIntegral turn)
                loop (turn + 1) (if previous /= 0 then turn - fromIntegral previous else 0)
    loop (length numbers) (last numbers)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let numbers = map read (splitOn "," fileContent)
        part1Res = numberSpoken numbers 2020
        part2Res = numberSpoken numbers 30000000

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
