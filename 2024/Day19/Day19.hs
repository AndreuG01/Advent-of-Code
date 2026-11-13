import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd, isPrefixOf)
import System.Environment (getArgs)

-- ways ! i counts the arrangements of the design from position i on. Every
-- arrangement starts with some towel that matches the beginning, followed by
-- any arrangement of what is left. The array is lazy, so each entry is worked
-- out once, the first time it's needed.
arrangements :: [String] -> String -> Int
arrangements patterns design = ways ! 0
  where
    size = length design
    ways = listArray (0, size) [count i | i <- [0 .. size]] :: Array Int Int
    count i
        | i == size = 1
        | otherwise = sum [ways ! (i + length towel) | towel <- patterns, towel `isPrefixOf` drop i design]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let patterns = words (filter (/= ',') (fileContent !! 0))
        designs = map (arrangements patterns) (drop 2 fileContent)

        part1Res = length (filter (> 0) designs)
        part2Res = sum designs

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
