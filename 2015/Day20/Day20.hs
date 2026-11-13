import Control.Monad (forM_)
import Data.Array.ST (newArray, readArray, runSTUArray, writeArray)
import Data.Array.Unboxed (UArray, (!))
import System.Environment (getArgs)

-- First house with at least target presents, when each elf leaves presents
-- per house and visits at most visits houses
firstHouse :: Int -> Int -> Int -> Int -> Int
firstHouse target presents visits limit = case [house | house <- [1 .. limit], houses ! house >= target] of
    (house : _) -> house
    [] -> 0
  where
    houses :: UArray Int Int
    houses = runSTUArray $ do
        arr <- newArray (0, limit) 0
        forM_ [1 .. limit] $ \elf -> do
            let lastHouse = min (elf * visits) limit
                visit house
                    | house > lastHouse = return ()
                    | otherwise = do
                        count <- readArray arr house
                        writeArray arr house (count + elf * presents)
                        visit (house + elf)
            visit elf
        return arr

main :: IO ()
main = do
    [path] <- getArgs
    target <- read <$> readFile path

    -- House n gets 10 presents from each elf that divides n, and house target / 10 + 1
    -- alone gets at least target presents from elf n, so the answer can't be further away
    let part1Res = firstHouse target 10 (target `div` 10 + 1) (target `div` 10 + 1)
        -- Part 2: each elf only visits 50 houses, but leaves 11 presents per house
        part2Res = firstHouse target 11 50 (target `div` 11 + 1)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
