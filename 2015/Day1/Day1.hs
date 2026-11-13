import Data.List (elemIndex, scanl')
import Data.Maybe (fromMaybe)
import System.Environment (getArgs)

step :: Int -> Char -> Int
step floor '(' = floor + 1
step floor _ = floor - 1

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (`elem` "()") <$> readFile path

    let floors = scanl' step 0 fileContent
        part1Res = last floors
        part2Res = fromMaybe 0 (elemIndex (-1) floors)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
