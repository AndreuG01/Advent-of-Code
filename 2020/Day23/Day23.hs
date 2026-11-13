{-# LANGUAGE BangPatterns #-}

import Control.Monad (forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.Base (unsafeRead, unsafeWrite)
import Data.Array.ST (STUArray, newArray, runSTUArray)
import Data.Array.Unboxed (UArray, (!))
import Data.Char (digitToInt, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

play :: [Int] -> Int -> UArray Int Int
play cups moves = runSTUArray $ do
    -- nextCup[c] = the cup clockwise of c, so moving cups is only changing three links
    let size = length cups
    nextCup <- newArray (0, size) 0
    forM_ (zip cups (tail cups ++ [head cups])) $ \(cup, next) -> unsafeWrite nextCup cup next

    let previous cup = if cup == 1 then size else cup - 1
        loop :: STUArray s Int Int -> Int -> Int -> ST s ()
        loop array !move !current
            | move == moves = return ()
            | otherwise = do
                first <- unsafeRead array current
                second <- unsafeRead array first
                third <- unsafeRead array second
                let destination = head [cup | cup <- iterate previous (previous current), cup /= first, cup /= second, cup /= third]
                afterThird <- unsafeRead array third
                afterDestination <- unsafeRead array destination
                unsafeWrite array current afterThird
                unsafeWrite array third afterDestination
                unsafeWrite array destination first
                loop array (move + 1) afterThird
    loop nextCup 0 (head cups)
    return nextCup

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let labels = map digitToInt fileContent

        nextCup = play labels 100
        part1Res = concatMap show (takeWhile (/= 1) (tail (iterate (nextCup !) 1)))

        -- Part 2: the same game with many more cups
        bigNext = play (labels ++ [maximum labels + 1 .. 1000000]) 10000000
        part2Res = (bigNext ! 1) * (bigNext ! (bigNext ! 1))

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
