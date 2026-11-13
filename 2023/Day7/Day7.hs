import Data.List (elemIndex, sortBy)
import qualified Data.Map.Strict as Map
import Data.Ord (Down (..), comparing)
import System.Environment (getArgs)

strengthPart1, strengthPart2 :: String
strengthPart1 = "23456789TJQKA"
strengthPart2 = "J23456789TQKA"

-- Letters and how many times they appear, the most repeated first. Ties keep
-- the order in which the letters first appear
occurencesHand :: String -> [(Char, Int)]
occurencesHand handStr = sortBy (comparing (Down . snd)) (foldl add [] handStr)
  where
    add handMap letter
        | letter `elem` map fst handMap = [(other, if other == letter then amount + 1 else amount) | (other, amount) <- handMap]
        | otherwise = handMap ++ [(letter, 1)]

assignJ :: [(Char, Int)] -> [(Char, Int)]
assignJ handMap = [(letter, amount + if i == target then numJ else 0) | (i, (letter, amount)) <- zip [0 :: Int ..] withoutJ]
  where
    numJ = sum [amount | ('J', amount) <- handMap]
    withoutJ = [(letter, if letter == 'J' then 0 else amount) | (letter, amount) <- handMap]
    target = if fst (head handMap) == 'J' && length handMap > 1 then 1 else 0

assignScore :: [(Char, Int)] -> Int
assignScore handMap
    | countWith 5 > 0 = 6 -- Five of a kind
    | countWith 4 > 0 = 5 -- Four of a kind
    | countWith 3 > 0 && countWith 2 > 0 = 4 -- Full house
    | countWith 3 > 0 = 3 -- Three of a kind
    | countWith 2 == 2 = 2 -- Two pair
    | countWith 2 > 0 = 1 -- One pair
    | otherwise = 0 -- High card
  where
    countWith amount = length (filter ((== amount) . snd) handMap)

-- The strongest hand goes first
compareHands :: String -> (String, Int) -> (String, Int) -> Ordering
compareHands strength (cards1, score1) (cards2, score2) =
    compare score2 score1 <> compare (map strengthOf cards2) (map strengthOf cards1)
  where
    strengthOf card = elemIndex card strength

totalWinnings :: Map.Map String Int -> String -> [(String, Int)] -> Int
totalWinnings bids strength handScores = sum (zipWith (\i (hand, _) -> bids Map.! hand * (totalCards - i)) [0 ..] sorted)
  where
    sorted = sortBy (compareHands strength) handScores
    totalCards = length handScores

main :: IO ()
main = do
    [path] <- getArgs
    hands <- map ((\[hand, bid] -> (hand, read bid)) . words) . lines <$> readFile path

    let bids = Map.fromList hands
        handScoresPart1 = [(hand, assignScore (occurencesHand hand)) | (hand, _) <- hands]
        handScoresPart2 = [(hand, assignScore (assignJ (occurencesHand hand))) | (hand, _) <- hands]

        part1Res = totalWinnings bids strengthPart1 handScoresPart1
        part2Res = totalWinnings bids strengthPart2 handScoresPart2

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
