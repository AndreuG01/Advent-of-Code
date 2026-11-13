import Data.Char (isSpace)
import Data.List (dropWhileEnd, isPrefixOf, mapAccumL)
import qualified Data.Set as Set
import System.Environment (getArgs)

-- North, east, south, west: turning right moves one place forward in this list
directions :: [(Int, Int)]
directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]

-- Walk block by block: part 2 also counts the corners we only pass through
walk :: (Int, (Int, Int)) -> String -> ((Int, (Int, Int)), [(Int, Int)])
walk (facing, (x, y)) (turn : blocks) = ((newFacing, end), positions)
  where
    newFacing = (facing + (if turn == 'R' then 1 else 3)) `mod` 4
    (dx, dy) = directions !! newFacing
    positions = [(x + dx * k, y + dy * k) | k <- [1 .. read blocks]]
    end = if null positions then (x, y) else last positions
walk state [] = (state, [])

firstRepeat :: Set.Set (Int, Int) -> [(Int, Int)] -> Maybe (Int, Int)
firstRepeat _ [] = Nothing
firstRepeat visited (position : rest)
    | position `Set.member` visited = Just position
    | otherwise = firstRepeat (Set.insert position visited) rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let ((_, (x, y)), steps) = mapAccumL walk (0, (0, 0)) (splitOn ", " fileContent)
        part1Res = abs x + abs y
        part2Res = maybe 0 (\(a, b) -> abs a + abs b) (firstRepeat (Set.singleton (0, 0)) (concat steps))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: String -> String -> [String]
splitOn separator text = go [] text
  where
    go current rest
        | separator `isPrefixOf` rest = reverse current : go [] (drop (length separator) rest)
        | null rest = [reverse current]
        | otherwise = go (head rest : current) (tail rest)
