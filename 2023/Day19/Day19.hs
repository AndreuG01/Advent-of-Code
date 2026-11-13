import Data.List (elemIndex)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

data Rule = Rule
    { category :: Maybe Int -- Position in "xmas", Nothing for the last rule of a workflow
    , operator :: Char
    , value :: Int
    , target :: String
    }

type Workflows = Map.Map String [Rule]

splitOn :: Char -> String -> [String]
splitOn sep text = case break (== sep) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn sep rest

parseWorkflow :: String -> (String, [Rule])
parseWorkflow line = (name, map parseRule (splitOn ',' (init rulesText)))
  where
    (name, _ : rulesText) = break (== '{') line
    parseRule rule = case break (== ':') rule of
        (condition, _ : ruleTarget) -> Rule (elemIndex (head condition) "xmas") (condition !! 1) (read (drop 2 condition)) ruleTarget
        _ -> Rule Nothing ' ' 0 rule

parsePart :: String -> [Int]
parsePart line = [read (drop 2 rating) | rating <- splitOn ',' (init (tail line))]

matches :: Rule -> [Int] -> Bool
matches (Rule Nothing _ _ _) _ = True
matches (Rule (Just index) '<' limit _) part = part !! index < limit
matches (Rule (Just index) _ limit _) part = part !! index > limit

isAccepted :: Workflows -> [Int] -> Bool
isAccepted workflows part = go "in"
  where
    go "A" = True
    go "R" = False
    go name = go (target (head (filter (`matches` part) (workflows Map.! name))))

-- ranges = lowest and highest of the parts still in this branch, for each category
countAccepted :: Workflows -> String -> [(Int, Int)] -> Int
countAccepted _ "R" _ = 0
countAccepted _ "A" ranges = product [high - low + 1 | (low, high) <- ranges]
countAccepted workflows name startRanges = go (workflows Map.! name) startRanges
  where
    go [] _ = 0
    go (Rule Nothing _ _ ruleTarget : _) ranges = countAccepted workflows ruleTarget ranges
    go (Rule (Just index) op limit ruleTarget : rest) ranges =
        let (low, high) = ranges !! index
            (matching, remaining)
                | op == '<' = ((low, min high (limit - 1)), (max low limit, high))
                | otherwise = ((max low (limit + 1), high), (low, min high limit))
            with span = [if i == index then span else range | (i, range) <- zip [0 ..] ranges]
            here = if fst matching <= snd matching then countAccepted workflows ruleTarget (with matching) else 0
         in here + if fst remaining > snd remaining then 0 else go rest (with remaining)

main :: IO ()
main = do
    [path] <- getArgs
    (workflowLines, _ : partLines) <- break null . lines <$> readFile path

    let workflows = Map.fromList (map parseWorkflow workflowLines)
        parts = map parsePart partLines

        part1Res = sum [sum part | part <- parts, isAccepted workflows part]
        part2Res = countAccepted workflows "in" (replicate 4 (1, 4000))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
