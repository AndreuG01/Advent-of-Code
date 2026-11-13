{-# LANGUAGE BangPatterns #-}

import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

-- A queue made of two lists: the front, and the back in reverse
data Queue = Queue !Int [Int] [Int]

fromList :: [Int] -> Queue
fromList elves = Queue (length elves) elves []

size :: Queue -> Int
size (Queue n _ _) = n

push :: Int -> Queue -> Queue
push !elf (Queue n front back) = Queue (n + 1) front (elf : back)

pop :: Queue -> (Int, Queue)
pop (Queue n (elf : front) back) = (elf, Queue (n - 1) front back)
pop (Queue n [] back) = pop (Queue n (reverse back) [])

stealFromNext :: Int -> Int
stealFromNext numElves = go (fromList [1 .. numElves])
  where
    go elves
        | size elves <= 1 = fst (pop elves)
        | otherwise =
            let (current, rest) = pop elves -- the current elf goes to the back
                (_, remaining) = pop (push current rest) -- and the next one leaves
             in go remaining

stealFromAcross :: Int -> Int
stealFromAcross numElves = go (fromList [1 .. numElves `div` 2]) (fromList [numElves `div` 2 + 1 .. numElves])
  where
    -- Two halves: the current elf is the front of left, the one across is the
    -- front of right. Removing from the middle of a list would be far too slow
    go left right
        | size left == 0 = fst (pop right)
        | otherwise =
            let (_, rightRest) = pop right
                (current, newLeft) = pop left
                newRight = push current rightRest
             in -- The current elf moved to the other side: balance the halves again
                if size newRight - size newLeft > 1
                    then let (elf, balanced) = pop newRight in go (push elf newLeft) balanced
                    else go newLeft newRight

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let numElves = read fileContent
        part1Res = stealFromNext numElves
        part2Res = stealFromAcross numElves

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
