import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf, minimumBy)
import Data.Ord (comparing)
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

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [earliestLine, busLine] = lines fileContent
        earliest = read earliestLine :: Int
        -- (position in the list, bus ID), ignoring the buses out of service
        buses = [(i, read bus) | (i, bus) <- zip [0 ..] (splitOn "," busLine), bus /= "x"] :: [(Int, Int)]

        (bestWait, bestBus) = minimumBy (comparing fst) [((-earliest) `mod` bus, bus) | (_, bus) <- buses]
        part1Res = bestBus * bestWait

        -- Part 2: once a timestamp works for some buses, it works again every lcm of them
        -- (the IDs are prime, so their product), so each new bus is found jumping by that step
        addBus (time, step) (position, bus) = (head [t | t <- [time, time + step ..], (t + position) `mod` bus == 0], step * bus)
        part2Res = fst (foldl' addBus (0, 1) buses)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
