import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Returns (numbers after the node, sum of its metadata, value of the node)
readNode :: [Int] -> ([Int], Int, Int)
readNode (numChildren : numMetadata : rest) = (after, metadataSum, value)
  where
    readChildren 0 numbers = (numbers, [])
    readChildren n numbers =
        let (numbers', childSum, childValue) = readNode numbers
            (numbers'', children) = readChildren (n - 1) numbers'
         in (numbers'', (childSum, childValue) : children)

    (afterChildren, children) = readChildren numChildren rest
    (metadata, after) = splitAt numMetadata afterChildren
    metadataSum = sum (map fst children) + sum metadata
    childValues = map snd children
    value
        | numChildren == 0 = sum metadata
        -- Metadata entries are 1-based indexes; the ones out of range count as 0
        | otherwise = sum [childValues !! (m - 1) | m <- metadata, 1 <= m, m <= numChildren]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let (_, part1Res, part2Res) = readNode (map read (words fileContent))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
