import Data.List (sortBy)
import Data.Ord (Down (..), comparing)
import System.Environment (getArgs)

-- Groups the lines between empty lines
splitBlank :: [String] -> [[String]]
splitBlank ls = case break null ls of
    (group, []) -> [group]
    (group, _ : rest) -> group : splitBlank rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let calories = sortBy (comparing Down) [sum (map read elf) | elf <- splitBlank fileContent, not (null elf)] :: [Int]
        part1Res = head calories
        part2Res = sum (take 3 calories)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
