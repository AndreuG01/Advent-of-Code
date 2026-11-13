import Data.Maybe (fromMaybe)
import System.Environment (getArgs)

-- PART 1: X, Y, Z are rock, paper, scissors. PART 2: X -> lose, Y -> draw, Z -> win
scores1, scores2 :: [(String, Int)]
scores1 = [("A X", 4), ("A Y", 8), ("A Z", 3), ("B X", 1), ("B Y", 5), ("B Z", 9), ("C X", 7), ("C Y", 2), ("C Z", 6)]
scores2 = [("A X", 3), ("A Y", 4), ("A Z", 8), ("B X", 1), ("B Y", 5), ("B Z", 9), ("C X", 2), ("C Y", 6), ("C Z", 7)]

score :: [(String, Int)] -> String -> Int
score scores line = fromMaybe 0 (lookup line scores)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let part1Res = sum (map (score scores1) fileContent)
        part2Res = sum (map (score scores2) fileContent)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
