import qualified Data.Map as Map
import System.Environment (getArgs)

target :: Map.Map String Int
target =
    Map.fromList
        [ ("children", 3), ("cats", 7), ("samoyeds", 2), ("pomeranians", 3), ("akitas", 0)
        , ("vizslas", 0), ("goldfish", 5), ("trees", 3), ("cars", 2), ("perfumes", 1)
        ]

-- e.g. "Sue 1: cars: 9, akitas: 3, goldfish: 0" becomes [("cars", 9), ...]
parse :: String -> [(String, Int)]
parse line = pairs (drop 2 (words (filter (`notElem` ":,") line)))
  where
    pairs (detect : val : rest) = (detect, read val) : pairs rest
    pairs _ = []

matches :: (String, Int) -> Bool
matches (detect, val) = target Map.! detect == val

-- Part 2: cats and trees are lower bounds, pomeranians and goldfish upper bounds
matches2 :: (String, Int) -> Bool
matches2 (detect, val)
    | detect `elem` ["cats", "trees"] = val > expected
    | detect `elem` ["pomeranians", "goldfish"] = val < expected
    | otherwise = val == expected
  where
    expected = target Map.! detect

-- The last Sue that fits, or 0
lastSue :: ((String, Int) -> Bool) -> [[(String, Int)]] -> Int
lastSue rule sues = last (0 : [i | (i, sue) <- zip [1 ..] sues, all rule sue])

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    putStrLn ("Part 1 res: " ++ show (lastSue matches fileContent))
    putStrLn ("Part 2 res: " ++ show (lastSue matches2 fileContent))
