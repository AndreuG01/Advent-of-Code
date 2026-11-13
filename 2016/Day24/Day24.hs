import Data.Array (Array, listArray, (!))
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, foldl', permutations)
import qualified Data.Map.Strict as Map
import Data.Sequence (ViewL (..), viewl, (|>))
import qualified Data.Sequence as Seq
import System.Environment (getArgs)

type Point = (Int, Int)

distancesFrom :: Array Point Char -> Point -> Map.Map Point Int
distancesFrom grid start = go (Seq.singleton start) (Map.singleton start 0)
  where
    go queue steps = case viewl queue of
        EmptyL -> steps
        current@(x, y) :< rest ->
            let new = [next | next@(nextX, nextY) <- [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)], grid ! (nextY, nextX) /= '#', Map.notMember next steps]
                distance = steps Map.! current + 1
             in go (foldl' (|>) rest new) (foldl' (\known next -> Map.insert next distance known) steps new)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let rows = lines fileContent
        grid = listArray ((0, 0), (length rows - 1, length (head rows) - 1)) (concat rows)
        locations = Map.fromList [(char, (x, y)) | (y, line) <- zip [0 ..] rows, (x, char) <- zip [0 ..] line, isDigit char]
        -- Walk the maze once per location, and the rest is the travelling salesman
        -- problem with only a few places
        distances =
            Map.fromList
                [ ((name, other), steps Map.! otherPosition)
                | (name, position) <- Map.toList locations
                , let steps = distancesFrom grid position
                , (other, otherPosition) <- Map.toList locations
                ]
        routeLength route = sum [distances Map.! pair | pair <- zip route (tail route)]
        routes = [('0' : order) | order <- permutations (filter (/= '0') (Map.keys locations))]
        part1Res = minimum (map routeLength routes)
        part2Res = minimum [routeLength route + distances Map.! (last route, '0') | route <- routes]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
