import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, elemIndex, foldl', isInfixOf, nub, sort)
import qualified Data.Map.Strict as Map
import Data.Maybe (fromJust)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The first element with the largest key, like Python's max
firstMaxOn :: Ord b => (a -> b) -> [a] -> a
firstMaxOn key = foldl1 (\best x -> if key x > key best then x else best)

-- (guard on duty, minute they fell asleep, minutes spent asleep as (guard, minute))
readShifts :: [String] -> [(Int, Int)]
readShifts = reverse . (\(_, _, asleep) -> asleep) . foldl' step (0, 0, [])
  where
    step (guard, fellAsleep, asleep) line
        | "Guard" `isInfixOf` line = (read (takeWhile isDigit (drop 1 (dropWhile (/= '#') line))), fellAsleep, asleep)
        | "falls asleep" `isInfixOf` line = (guard, minute, asleep)
        | otherwise = (guard, fellAsleep, reverse [(guard, m) | m <- [fellAsleep .. minute - 1]] ++ asleep)
      where
        minute = read (take 2 (drop 15 line))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The timestamps sort as plain text, so sorting the lines puts them in order
    let sleeping = readShifts (sort (lines fileContent))

        -- asleep[guard][minute] = how many days the guard slept during that minute
        asleep = Map.fromListWith (zipWith (+)) [(guard, [if m == minute then 1 else 0 | m <- [0 .. 59]]) | (guard, minute) <- sleeping]
        guards = nub (map fst sleeping) -- in the order they were first seen asleep
        minutes guard = asleep Map.! guard
        favourite guard = fromJust (elemIndex (maximum (minutes guard)) (minutes guard))

        -- Strategy 1: the guard who sleeps the most, and their favourite minute
        sleepiest = firstMaxOn (sum . minutes) guards
        part1Res = sleepiest * favourite sleepiest

        -- Strategy 2: the guard who sleeps the most on the same minute
        steadiest = firstMaxOn (maximum . minutes) guards
        part2Res = steadiest * favourite steadiest

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
