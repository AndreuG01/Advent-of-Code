import Data.List (nub, permutations, sort)
import qualified Data.Map as Map
import System.Environment (getArgs)

type Happiness = Map.Map (String, String) Int

-- e.g. "Alice would gain 54 happiness units by sitting next to Bob."
parse :: String -> ((String, String), Int)
parse line = ((person, init neighbour), if action == "gain" then read amount else -read amount)
  where
    (person : _ : action : amount : rest) = words line
    neighbour = last rest

totalHappiness :: Happiness -> [String] -> Int
totalHappiness happiness arrangement = sum [change a b + change b a | (a, b) <- zip arrangement (drop 1 arrangement ++ take 1 arrangement)]
  where
    -- "Me" is in no pair, so its happiness is 0 both ways
    change a b = Map.findWithDefault 0 (a, b) happiness

-- The table is round, so rotations are the same seating: fix the first
-- person and only try every order of the rest
bestArrangement :: Happiness -> [String] -> Int
bestArrangement happiness people = maximum [totalHappiness happiness (first : order) | order <- permutations rest]
  where
    (first : rest) = sort people

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    let happiness = Map.fromList fileContent
        people = nub (map (fst . fst) fileContent)
        part1Res = bestArrangement happiness people
        -- Part 2: add yourself, with 0 happiness towards and from everyone
        part2Res = bestArrangement happiness ("Me" : people)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
