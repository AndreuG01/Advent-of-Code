import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', sort)
import qualified Data.Map as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let sorted = sort (map read (lines fileContent)) :: [Int]
        adapters = 0 : sorted ++ [last sorted + 3] -- the outlet and the device

        differences = zipWith (-) (tail adapters) adapters
        part1Res = length (filter (== 1) differences) * length (filter (== 3) differences)

        -- Part 2: the ways to reach an adapter are the sum of the ways to reach
        -- the adapters up to 3 jolts below it
        addWays ways adapter = Map.insert adapter (sum [Map.findWithDefault 0 (adapter - step) ways | step <- [1, 2, 3]]) ways
        ways = foldl' addWays (Map.singleton 0 1) (tail adapters)
        part2Res = ways Map.! last adapters :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
