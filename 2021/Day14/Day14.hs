import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Pairs = Map.Map String Int

score :: Char -> Pairs -> Int
score lastLetter pairOccurrences = maximum counts - minimum counts
  where
    -- Every letter is the first of a pair, except the last letter of the polymer, which never changes
    letterOccurrences = Map.fromListWith (+) ((lastLetter, 1) : [(head pair, count) | (pair, count) <- Map.toList pairOccurrences])
    counts = Map.elems letterOccurrences

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let polymerTemplate = head fileContent
        intersectionRules = Map.fromList [(pair, inserted) | line <- drop 2 fileContent, let [pair, "->", [inserted]] = words line]

        -- The polymer doubles each step, so only count how many times each pair appears
        start = Map.fromListWith (+) [([first, second], 1) | (first, second) <- zip polymerTemplate (tail polymerTemplate)]
        step pairOccurrences =
            Map.fromListWith
                (+)
                [ (newPair, count)
                | (pair@[first, second], count) <- Map.toList pairOccurrences
                , let inserted = intersectionRules Map.! pair
                , newPair <- [[first, inserted], [inserted, second]]
                ]
        steps = iterate step start

        part1Res = score (last polymerTemplate) (steps !! 10)
        part2Res = score (last polymerTemplate) (steps !! 40)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
