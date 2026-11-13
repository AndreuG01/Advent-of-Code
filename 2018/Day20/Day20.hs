import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

direction :: Char -> (Int, Int)
direction 'N' = (0, -1)
direction 'S' = (0, 1)
direction 'E' = (1, 0)
direction _ = (-1, 0)

-- (distances to each room, where each open group started, current room)
type Walk = (Map.Map (Int, Int) Int, [(Int, Int)], (Int, Int))

step :: Walk -> Char -> Walk
step (distances, positions, room) char = case char of
    '(' -> (distances, room : positions, room)
    ')' -> let (start : rest) = positions in (distances, rest, start)
    '|' -> let (start : _) = positions in (distances, positions, start)
    _ ->
        let (dx, dy) = direction char
            doors = distances Map.! room + 1
            room' = (fst room + dx, snd room + dy)
         in (Map.insertWith min room' doors distances, positions, room')

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- Walk the regex once. distances[room] = fewest doors from the start
    let (distances, _, _) = foldl' step (Map.singleton (0, 0) 0, [], (0, 0)) (init (drop 1 fileContent))
        part1Res = maximum (Map.elems distances)
        part2Res = length (filter (>= 1000) (Map.elems distances))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
