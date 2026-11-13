import Control.Monad (forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, newArray, readArray, writeArray, getElems)
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import Data.STRef (newSTRef, readSTRef, writeSTRef)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

highScore :: Int -> Int -> Int
highScore numPlayers lastMarble = runST $ do
    -- The circle is a linked list kept in two arrays, indexed by marble
    next <- newArray (0, lastMarble) 0 :: ST s (STUArray s Int Int)
    prev <- newArray (0, lastMarble) 0 :: ST s (STUArray s Int Int)
    scores <- newArray (0, numPlayers - 1) 0 :: ST s (STUArray s Int Int)
    current <- newSTRef 0
    forM_ [1 .. lastMarble] $ \marble -> do
        curr <- readSTRef current
        if marble `mod` 23 == 0
            then do
                let back 0 m = return m
                    back n m = readArray prev m >>= back (n - 1 :: Int)
                removed <- back 7 curr
                score <- readArray scores (marble `mod` numPlayers)
                writeArray scores (marble `mod` numPlayers) (score + marble + removed)
                before <- readArray prev removed
                after <- readArray next removed
                writeArray next before after
                writeArray prev after before
                writeSTRef current after
            else do
                left <- readArray next curr
                right <- readArray next left
                writeArray next left marble
                writeArray prev marble left
                writeArray next marble right
                writeArray prev right marble
                writeSTRef current marble
    maximum <$> getElems scores

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "10 players; last marble is worth 1618 points"
    let ws = words fileContent
        numPlayers = read (ws !! 0)
        lastMarble = read (ws !! 6)
        part1Res = highScore numPlayers lastMarble
        part2Res = highScore numPlayers (lastMarble * 100)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
