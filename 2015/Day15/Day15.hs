import Data.List (transpose)
import System.Environment (getArgs)

combinationsSum :: Int -> Int -> [[Int]]
combinationsSum 1 total = [[total]] -- The last value has to be whatever is left
combinationsSum numElems total = [first : rest | first <- [0 .. total], rest <- combinationsSum (numElems - 1) (total - first)]

-- e.g. "Butterscotch: capacity -1, durability -2, flavor 6, texture 3, calories 8"
parse :: String -> [Int]
parse line = [read (filter (/= ',') (ws !! i)) | i <- [2, 4, 6, 8, 10]]
  where
    ws = words line

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    let properties = transpose fileContent
        multipliers = take 4 properties
        calories = properties !! 4
        score amounts = product [max 0 (sum (zipWith (*) prop amounts)) | prop <- multipliers]
        amountsList = combinationsSum (length fileContent) 100
        part1Res = maximum (map score amountsList)
        -- Part 2: only cookies with exactly 500 calories
        part2Res = maximum [score amounts | amounts <- amountsList, sum (zipWith (*) calories amounts) == 500]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
