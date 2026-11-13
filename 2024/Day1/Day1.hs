import Data.Char (isSpace)
import Data.List (dropWhileEnd, sort)
import qualified Data.Map.Strict as M
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let pairs = [(read a, read b) | line <- fileContent, let [a, b] = words line] :: [(Int, Int)]
        leftNums = sort (map fst pairs)
        rightNums = sort (map snd pairs)
        rightCounter = M.fromListWith (+) [(num, 1) | num <- rightNums]

        part1Res = sum (zipWith (\left right -> abs (right - left)) leftNums rightNums)
        part2Res = sum [num * M.findWithDefault 0 num rightCounter | num <- leftNums]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
