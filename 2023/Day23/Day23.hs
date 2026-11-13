import Data.Array
import Data.Bits (setBit, testBit)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Pos = (Int, Int)

type Graph = Array Int [(Int, Int)] -- Junction -> (junction, length)

allDirections :: [Pos]
allDirections = [(-1, 0), (1, 0), (0, -1), (0, 1)]

neighbours :: Array Pos Char -> Bool -> Pos -> [Pos]
neighbours grid useSlopes pos@(row, col) =
    [next | (rowDir, colDir) <- directions, let next = (row + rowDir, col + colDir), inRange (bounds grid) next, grid ! next /= '#']
  where
    directions = case grid ! pos of
        '^' | useSlopes -> [(-1, 0)]
        'v' | useSlopes -> [(1, 0)]
        '<' | useSlopes -> [(0, -1)]
        '>' | useSlopes -> [(0, 1)]
        _ -> allDirections

-- The map is made of long corridors: keep only the junctions and the length of the
-- corridors between them. The start is junction 0 and the end is junction 1
buildGraph :: Array Pos Char -> Pos -> Pos -> Bool -> Graph
buildGraph grid start end useSlopes = listArray (0, length junctions - 1) (map edges junctions)
  where
    junctions = start : end : [pos | (pos, tile) <- assocs grid, tile /= '#', length (neighbours grid False pos) > 2]
    ids = Map.fromList (zip junctions [0 ..])
    edges junction = [edge | first <- neighbours grid useSlopes junction, Just edge <- [follow junction first 1]]
    -- Walks a corridor. Nothing if a slope going against us blocks it
    follow previous pos len = case Map.lookup pos ids of
        Just junction -> Just (junction, len)
        Nothing -> case filter (/= previous) (neighbours grid useSlopes pos) of
            [] -> Nothing
            (next : _) -> follow pos next (len + 1)

-- The visited junctions are the bits of a number. Returns -1 when the end can't
-- be reached from pos
search :: Graph -> Int -> Int -> Int
search _ 1 _ = 0
search graph pos visited = maximum (-1 : [res + len | (neighbour, len) <- graph ! pos, not (testBit newVisited neighbour), let res = search graph neighbour newVisited, res >= 0])
  where
    newVisited = setBit visited pos

longestHike :: Graph -> Int
longestHike graph = search graph 0 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        grid = listArray ((0, 0), (numRows - 1, length (head fileContent) - 1)) (concat fileContent)
        start = (0, length (takeWhile (/= '.') (head fileContent)))
        end = (numRows - 1, length (takeWhile (/= '.') (last fileContent)))

    putStrLn ("Part 1 res: " ++ show (longestHike (buildGraph grid start end True)))
    putStrLn ("Part 2 res: " ++ show (longestHike (buildGraph grid start end False)))
