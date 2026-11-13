import Data.List (delete, foldl', sort)
import qualified Data.Map as Map
import System.Environment (getArgs)

matches :: String -> String -> Int
matches signal other = length (filter (`elem` signal) other)

decode :: String -> (Int, Int)
decode line = (easyDigits, value)
  where
    fields = words line
    signals = take 10 fields
    output = drop 11 fields

    easyDigits = length (filter ((`elem` [2, 3, 4, 7]) . length) output)

    withLength size = filter ((== size) . length) signals
    [one] = withLength 2
    [four] = withLength 4
    [seven] = withLength 3
    [eight] = withLength 7
    fiveLengthList = withLength 5
    sixLengthList = withLength 6

    -- Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
    three = head [signal | signal <- fiveLengthList, matches signal one == 2]
    -- Given a 4 and 2, 5, the 5 has 3 of its segments
    five = head [signal | signal <- delete three fiveLengthList, matches signal four == 3]
    -- The remaining number is the 2
    [two] = delete five (delete three fiveLengthList)

    -- Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
    six = head [signal | signal <- sixLengthList, matches signal seven /= 3]
    -- Given a 4 and 0, 9, the 9 has its 4 segments
    nine = head [signal | signal <- delete six sixLengthList, matches signal four == 4]
    -- The remaining number is the 0
    [zero] = delete nine (delete six sixLengthList)

    sortedNumbers = Map.fromList (zip (map sort [zero, one, two, three, four, five, six, seven, eight, nine]) [0 ..])
    value = foldl' (\total digit -> total * 10 + sortedNumbers Map.! sort digit) 0 output

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let decoded = map decode fileContent
        part1Res = sum (map fst decoded)
        part2Res = sum (map snd decoded)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
