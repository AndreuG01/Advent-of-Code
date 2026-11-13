import Data.Char (isSpace)
import qualified Data.IntSet as IntSet
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (part, _ : rest) -> part : splitOn separator rest
    (part, []) -> [part]

distance :: [Int] -> [Int] -> Int
distance a b = sum [abs (x - y) | (x, y) <- zip a b]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let points = zip [0 :: Int ..] [map read (splitOn ',' line) | line <- lines fileContent] :: [(Int, [Int])]

        -- Flood fill: every point reached from a new one is in its constellation
        fill visited [] = visited
        fill visited (curr : pending) =
            let near = [other | (other, point) <- points, not (IntSet.member other visited), distance (snd (points !! curr)) point <= 3]
             in fill (foldr IntSet.insert visited near) (near ++ pending)

        count (visited, constellations) (start, _)
            | IntSet.member start visited = (visited, constellations)
            | otherwise = (fill (IntSet.insert start visited) [start], constellations + 1)

        (_, part1Res) = foldl count (IntSet.empty, 0 :: Int) points
        part2Res = 0 :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
