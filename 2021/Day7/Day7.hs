import Data.List (sort)
import System.Environment (getArgs)

summatory :: Int -> Int
summatory number = number * (number + 1) `div` 2

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numbers = sort (read ("[" ++ head fileContent ++ "]")) :: [Int]
        -- If we sort the numbers, the position closer to all the others is the middle one
        midPosition = numbers !! (length numbers `div` 2)
        part1Res = sum [abs (number - midPosition) | number <- numbers]
        part2Res = minimum [sum [summatory (abs (i - number)) | number <- numbers] | i <- [0 .. length numbers - 1]]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
