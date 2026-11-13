import Data.Char (isSpace)
import Data.List (dropWhileEnd, sort, transpose)
import System.Environment (getArgs)

isTriangle :: [Int] -> Bool
isTriangle sides = let [a, b, c] = sort sides in a + b > c

chunksOf :: Int -> [a] -> [[a]]
chunksOf _ [] = []
chunksOf n items = take n items : chunksOf n (drop n items)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let rows = [map read (words line) | line <- lines fileContent] :: [[Int]]
        part1Res = length (filter isTriangle rows)
        -- Part 2: every three rows hold three triangles, one per column
        part2Res = length [() | group <- chunksOf 3 rows, length group == 3, column <- transpose group, isTriangle column]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
