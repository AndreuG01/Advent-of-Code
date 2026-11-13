import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as S
import System.Environment (getArgs)

-- Indexed by (y, x)
type Grid = UArray (Int, Int) Char

direction :: Int -> (Int, Int)
direction dirIdx = [(0, -1), (1, 0), (0, 1), (-1, 0)] !! dirIdx

outside :: Grid -> (Int, Int) -> Bool
outside grid (x, y) = not (inRange (bounds grid) (y, x))

route :: Grid -> (Int, Int) -> S.Set (Int, Int)
route grid start = walk start 0 (S.singleton start)
  where
    walk (x, y) dirIdx visited
        | outside grid next = visited
        | grid ! (ny, nx) == '#' = walk (x, y) ((dirIdx + 1) `mod` 4) visited
        | otherwise = walk next dirIdx (S.insert next visited)
      where
        (dx, dy) = direction dirIdx
        next@(nx, ny) = (x + dx, y + dy)

getsStuck :: Grid -> (Int, Int) -> (Int, Int) -> Bool
getsStuck grid start extra = walk start 0 S.empty
  where
    -- Remembering the state only when the guard turns is enough to spot a loop
    walk (x, y) dirIdx turns
        | outside grid next = False
        | grid ! (ny, nx) == '#' || next == extra =
            S.member (x, y, dirIdx) turns || walk (x, y) ((dirIdx + 1) `mod` 4) (S.insert (x, y, dirIdx) turns)
        | otherwise = walk next dirIdx turns
      where
        (dx, dy) = direction dirIdx
        next@(nx, ny) = (x + dx, y + dy)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid
        (start : _) = [(x, y) | ((y, x), char) <- assocs grid, char == '^']
        visited = route grid start

    putStrLn ("Part 1 res: " ++ show (S.size visited))

    -- Part 2: an extra obstruction only changes the route if the guard would
    -- walk into it, so the only candidates are the cells of the original route.
    let part2Res = length [() | cell <- S.toList visited, cell /= start, getsStuck grid start cell]
    putStrLn ("Part 2 res: " ++ show part2Res)
