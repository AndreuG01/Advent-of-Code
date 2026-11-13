import Data.Char (isDigit, isSpace)
import Data.Function (on)
import Data.List (dropWhileEnd, foldl', groupBy, isPrefixOf)
import qualified Data.Map.Strict as Map
import Data.Sequence (ViewL (..), viewl, (|>))
import qualified Data.Sequence as Seq
import qualified Data.Set as Set
import System.Environment (getArgs)

type Point = (Int, Int)

numbers :: String -> [Int]
numbers line = [read group | group <- groupBy ((==) `on` isDigit) line, isDigit (head group)]

-- The hole and the goal data move together: the state is where both are
search :: Map.Map Point (Int, Int) -> Int -> Seq.Seq (Point, Point, Int) -> Set.Set (Point, Point) -> Int
search nodes holeSize queue seen = case viewl queue of
    EmptyL -> 0
    (hole@(x, y), goalData, steps) :< rest
        | goalData == (0, 0) -> steps
        | otherwise -> search nodes holeSize (foldl' (|>) rest new) (foldl' (flip Set.insert) seen [(a, b) | (a, b, _) <- new])
      where
        new =
            [ (next, newData, steps + 1)
            | next <- [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
            , Just (_, used) <- [Map.lookup next nodes]
            , used <= holeSize
            , -- The data of next goes to the hole: if it's the goal data, it moves too
              let newData = if next == goalData then hole else goalData
            , Set.notMember (next, newData) seen
            ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- nodes ! (x, y) = (size, used), e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
    let nodes = Map.fromList [((x, y), (size, used)) | line <- lines fileContent, "/dev" `isPrefixOf` line, let (x : y : size : used : _) = numbers line]
        nodeList = Map.toList nodes
        part1Res = length [() | (a, (_, usedA)) <- nodeList, (b, (sizeB, usedB)) <- nodeList, a /= b, usedA /= 0, usedA <= sizeB - usedB]

        -- Part 2: there's only one empty node, and data can only move into it, so moving
        -- data is the same as moving the hole. Nodes with more data than the hole's size
        -- never fit anywhere: they are walls
        empty = head [position | (position, (_, used)) <- nodeList, used == 0]
        holeSize = fst (nodes Map.! empty)
        goal = (maximum [x | ((x, y), _) <- nodeList, y == 0], 0)
        part2Res = search nodes holeSize (Seq.singleton (empty, goal, 0)) (Set.singleton (empty, goal))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
