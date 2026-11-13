{-# LANGUAGE BangPatterns #-}

import Data.Array
import Data.Array.Unboxed (UArray)
import qualified Data.Array.Unboxed as U
import Data.Bits ((.&.), (.|.), shiftL)
import Data.Char (isDigit)
import Data.List (foldl')
import qualified Data.IntMap.Strict as IntMap
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    valves <- map words . filter (not . null) . lines <$> readFile path

    -- e.g. "Valve AA has flow rate=0; tunnels lead to valves DD, II, BB"
    let n = length valves
        index = Map.fromList (zip [w !! 1 | w <- valves] [0 ..])
        flows = listArray (0, n - 1) [read (filter isDigit (w !! 4)) | w <- valves] :: Array Int Int
        tunnels = [map (filter (/= ',')) (drop 9 w) | w <- valves]

        -- Floyd-Warshall: time from every valve to every other one
        start = U.listArray ((0, 0), (n - 1, n - 1)) [if i == j then 0 else if (j `elem` map (index Map.!) (tunnels !! i)) then 1 else 1000000 | i <- [0 .. n - 1], j <- [0 .. n - 1]] :: UArray (Int, Int) Int
        through d k = U.listArray ((0, 0), (n - 1, n - 1)) [min (d U.! (i, j)) (d U.! (i, k) + d U.! (k, j)) | i <- [0 .. n - 1], j <- [0 .. n - 1]]
        dist = foldl' through start [0 .. n - 1]

        useful = [i | i <- [0 .. n - 1], flows ! i > 0] -- the valves with flow

        -- Tries every order of opening valves, keeping the best pressure for each set of opened valves
        search valve timeLeft opened pressure best =
            foldl' tryValve (IntMap.insertWith max opened pressure best) (zip [0 ..] useful)
          where
            tryValve acc (i, target)
                | opened .&. (1 `shiftL` i) /= 0 = acc
                | remaining <= 0 = acc
                | otherwise = search target remaining (opened .|. (1 `shiftL` i)) (pressure + remaining * flows ! target) acc
              where
                remaining = timeLeft - dist U.! (valve, target) - 1

        aa = index Map.! "AA"
        part1Res = maximum (IntMap.elems (search aa 30 0 0 IntMap.empty))

        -- Part 2: you and the elephant open different valves, so look for two sets with nothing in common
        options = IntMap.toList (search aa 26 0 0 IntMap.empty)
        numOptions = length options
        sets = U.listArray (0, numOptions - 1) (map fst options) :: UArray Int Int
        pressures = U.listArray (0, numOptions - 1) (map snd options) :: UArray Int Int
        bestPair !best i j
            | i >= numOptions = best
            | j >= numOptions = bestPair best (i + 1) (i + 1)
            | sets U.! i .&. sets U.! j == 0 = bestPair (max best (pressures U.! i + pressures U.! j)) i (j + 1)
            | otherwise = bestPair best i (j + 1)
        part2Res = bestPair 0 0 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
