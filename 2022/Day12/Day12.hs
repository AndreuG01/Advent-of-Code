import Data.Array
import Data.Char (ord)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Point = (Int, Int)

height :: Char -> Int
height 'S' = ord 'a'
height 'E' = ord 'z'
height char = ord char

-- Breadth first search, one distance at a time. It goes backwards from the end, so both parts can
-- start from E: going from a to b backwards is a forwards step from b to a
shortestPath :: Array Point Char -> Point -> Set.Set Point -> Int
shortestPath grid start goals = go (Set.singleton start) (Set.singleton start) 0
  where
    go frontier visited cost
        | Set.null frontier = -1
        | any (`Set.member` goals) (Set.toList frontier) = cost
        | otherwise =
            let next = Set.fromList [p | (i, j) <- Set.toList frontier, p <- [(i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)], inRange (bounds grid) p, not (Set.member p visited), height (grid ! (i, j)) <= height (grid ! p) + 1]
             in go next (Set.union visited next) (cost + 1)

main :: IO ()
main = do
    [path] <- getArgs
    rowsText <- filter (not . null) . lines <$> readFile path

    let rows = length rowsText
        columns = length (head rowsText)
        grid = listArray ((0, 0), (rows - 1, columns - 1)) (concat rowsText)
        find char = head [p | (p, c) <- assocs grid, c == char]
        lowest = Set.fromList [p | (p, c) <- assocs grid, height c == ord 'a']
        part1Res = shortestPath grid (find 'E') (Set.singleton (find 'S'))
        part2Res = shortestPath grid (find 'E') lowest

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
