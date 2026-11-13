import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isInfixOf, isPrefixOf, sort)
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The example uses a smaller range of addresses
    let maxIp = if "example" `isInfixOf` path then 9 else 4294967295 :: Int
        ranges = sort [(read start, read end) | line <- lines fileContent, let [start, end] = splitOn "-" line] :: [(Int, Int)]
        -- The lowest free address found, the free count, and the lowest address
        -- not blocked by the ranges seen so far
        step (lowest, free, nextFree) (start, end)
            | start > nextFree = (maybe (Just nextFree) Just lowest, free + start - nextFree, max nextFree (end + 1))
            | otherwise = (lowest, free, max nextFree (end + 1))
        (lowestFree, freeCount, lastFree) = foldl' step (Nothing, 0, 0) ranges
        part1Res = maybe lastFree id lowestFree
        part2Res = freeCount + max 0 (maxIp + 1 - lastFree)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: String -> String -> [String]
splitOn separator text = go [] text
  where
    go current rest
        | separator `isPrefixOf` rest = reverse current : go [] (drop (length separator) rest)
        | null rest = [reverse current]
        | otherwise = go (head rest : current) (tail rest)
