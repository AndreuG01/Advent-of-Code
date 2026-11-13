import Data.Array
import Data.List (elemIndex)
import Data.Maybe (fromMaybe)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Position = (Int, Int)

main :: IO ()
main = do
    [path] <- getArgs
    valleyText <- filter (not . null) . lines <$> readFile path

    let rows = length valleyText
        columns = length (head valleyText)
        valley = listArray ((0, 0), (rows - 1, columns - 1)) (concat valleyText)

        isFree (row, column) time
            -- The blizzards never change, so look back in the map instead of moving them
            | row < 0 || row >= rows || valley ! (row, column) == '#' = False
            | row == 0 || row == rows - 1 = True -- the blizzards never reach the entrance and the exit
            | otherwise =
                valley ! (row, 1 + (c - time) `mod` width) /= '>'
                    && valley ! (row, 1 + (c + time) `mod` width) /= '<'
                    && valley ! (1 + (r - time) `mod` height, column) /= 'v'
                    && valley ! (1 + (r + time) `mod` height, column) /= '^'
          where
            height = rows - 2
            width = columns - 2
            r = row - 1
            c = column - 1

        -- Breadth first search, minute by minute. Returns the minute of arrival.
        travel start goal = go (Set.singleton start)
          where
            go positions time
                | Set.member goal next = time + 1
                | otherwise = go next (time + 1)
              where
                next = Set.fromList [p | (row, column) <- Set.toList positions, (i, j) <- [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)], let p = (row + i, column + j), isFree p (time + 1)]

        start = (0, fromMaybe 0 (elemIndex '.' (head valleyText)))
        goal = (rows - 1, fromMaybe 0 (elemIndex '.' (last valleyText)))

        part1Res = travel start goal 0
        back = travel goal start part1Res
        part2Res = travel start goal back

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
