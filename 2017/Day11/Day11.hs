import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import System.Environment (getArgs)

-- Axial coordinates for a hex grid
move :: String -> (Int, Int)
move "n" = (0, -1)
move "ne" = (1, -1)
move "se" = (1, 0)
move "s" = (0, 1)
move "sw" = (-1, 1)
move _ = (-1, 0) -- nw

distance :: Int -> Int -> Int
distance q r = (abs q + abs r + abs (q + r)) `div` 2

walk :: (Int, Int, Int) -> String -> (Int, Int, Int)
walk (!q, !r, !furthest) step = (newQ, newR, max furthest (distance newQ newR))
  where
    (dq, dr) = move step
    newQ = q + dq
    newR = r + dr

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn separator rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let (q, r, part2Res) = foldl' walk (0, 0, 0) (splitOn ',' fileContent)
        part1Res = distance q r

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
