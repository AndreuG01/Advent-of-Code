import Data.List (foldl')
import System.Environment (getArgs)

countZeroFreq :: [String] -> [Int]
countZeroFreq numbers = [length (filter ((== '0') . (!! i)) numbers) | i <- [0 .. length (head numbers) - 1]]

binaryValue :: String -> Int
binaryValue = foldl' (\value bit -> value * 2 + if bit == '1' then 1 else 0) 0

findRating :: [String] -> Bool -> Int
findRating numbers mostCommon = go numbers 0
  where
    go [number] _ = binaryValue number
    go remaining idxToCompare =
        -- Every time that we remove elements, we have to recalculate the frequencies
        let zerosWin = countZeroFreq remaining !! idxToCompare > length remaining `div` 2
            keep = if zerosWin == mostCommon then '0' else '1'
         in go (filter ((== keep) . (!! idxToCompare)) remaining) (idxToCompare + 1)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let zerosWin = [zeros > length fileContent `div` 2 | zeros <- countZeroFreq fileContent]
        gammaRate = [if wins then '0' else '1' | wins <- zerosWin]
        epsilonRate = [if wins then '1' else '0' | wins <- zerosWin]
        part1Res = binaryValue gammaRate * binaryValue epsilonRate
        part2Res = findRating fileContent True * findRating fileContent False

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
