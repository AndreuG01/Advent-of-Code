import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

direction :: Char -> (Int, Int)
direction 'R' = (1, 0)
direction 'L' = (-1, 0)
direction 'U' = (0, 1)
direction _ = (0, -1)

-- points[(x, y)] = the steps needed to reach that point for the first time
wirePoints :: String -> Map (Int, Int) Int
wirePoints path = Map.fromListWith (\_ first -> first) (zip visited [1 ..])
  where
    moves = concat [replicate (read (tail move)) (direction (head move)) | move <- splitOn ',' path]
    visited = tail (scanl (\(x, y) (dx, dy) -> (x + dx, y + dy)) (0, 0) moves)

main :: IO ()
main = do
    [path] <- getArgs
    [firstPath, secondPath] <- lines . strip <$> readFile path

    let crossings = Map.intersectionWith (+) (wirePoints firstPath) (wirePoints secondPath)
        part1Res = minimum [abs x + abs y | (x, y) <- Map.keys crossings]
        part2Res = minimum (Map.elems crossings)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
