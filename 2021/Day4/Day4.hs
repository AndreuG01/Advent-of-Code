import Data.List (delete, find, transpose)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Bingo = [[Int]]

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (field, []) -> [field]
    (field, _ : rest) -> field : splitOn separator rest

chunks :: Int -> [a] -> [[a]]
chunks _ [] = []
chunks size values = take size values : chunks size (drop size values)

readBingos :: [String] -> [Bingo]
readBingos boardLines = chunks 5 (chunks 5 (map read (concatMap words boardLines)))

bingoWins :: Set.Set Int -> Bingo -> Bool
bingoWins called bingo = any (all (`Set.member` called)) (bingo ++ transpose bingo)

getScoreBingo :: Set.Set Int -> Bingo -> Int -> Int
getScoreBingo called bingo lastNumCalled =
    sum [number | row <- bingo, number <- row, not (Set.member number called)] * lastNumCalled

-- Part 2: the last bingo to win
lastWinner :: [Bingo] -> [(Set.Set Int, Int)] -> Int
lastWinner _ [] = 0
lastWinner allBingos ((called, number) : rest) =
    case removeWinners allBingos of
        [bingo] | bingoWins called bingo -> getScoreBingo called bingo number
        remaining -> lastWinner remaining rest
  where
    -- More than one bingo can win at the same time, so all the winning ones have to go
    removeWinners bingos
        | length bingos /= 1, Just winner <- find (bingoWins called) bingos = removeWinners (delete winner bingos)
        | otherwise = bingos

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let intNumbers = map read (splitOn ',' (head fileContent)) :: [Int]
        allBingos = readBingos (tail fileContent)
        -- The numbers called so far, after each number
        calls = zip (tail (scanl (flip Set.insert) Set.empty intNumbers)) intNumbers

        -- Part 1: the first bingo to win
        part1Res = head [getScoreBingo called bingo number | (called, number) <- calls, Just bingo <- [find (bingoWins called) allBingos]]
        part2Res = lastWinner allBingos calls

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
