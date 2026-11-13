import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

concatenate :: Int -> Int -> Int
concatenate a b = a * until (> b) (* 10) 1 + b

-- No operation makes the value smaller, so stop as soon as it passes the target
betterAlternative :: Int -> [Int] -> Int -> Bool -> Bool
betterAlternative target values current extraOp
    | current > target = False
betterAlternative target [] current _ = current == target
betterAlternative target (value : rest) current extraOp =
    betterAlternative target rest (current + value) extraOp
        || betterAlternative target rest (current * value) extraOp
        || (extraOp && betterAlternative target rest (concatenate current value) extraOp)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let equations = [(read (init target), map read vals) | line <- fileContent, let target : vals = words line] :: [(Int, [Int])]
        part1Res = sum [target | (target, val : vals) <- equations, betterAlternative target vals val False]
        part2Res = sum [target | (target, val : vals) <- equations, betterAlternative target vals val True]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
