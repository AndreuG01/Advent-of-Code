import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as S
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Char
type Points = S.Set (Int, Int)

getPerimeter :: Points -> Int
getPerimeter points =
    length [() | (x, y) <- S.toList points, neighbour <- [(x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)], not (S.member neighbour points)]

-- A polygon has as many sides as corners, so count the corners of every
-- cell. Looking at two perpendicular neighbours (and the cell diagonal to
-- both): if neither is in the region it is an outer corner, and if both
-- are but the diagonal isn't it is an inner corner.
getSides :: Points -> Int
getSides points = length [() | (x, y) <- S.toList points, (dx, dy) <- [(-1, -1), (-1, 1), (1, -1), (1, 1)], isCorner x y dx dy]
  where
    isCorner x y dx dy =
        let sideA = S.member (x + dx, y) points
            sideB = S.member (x, y + dy) points
            diagonal = S.member (x + dx, y + dy) points
         in (not sideA && not sideB) || (sideA && sideB && not diagonal)

dfs :: Grid -> (Int, Int) -> Points
dfs grid start = go [start] (S.singleton start)
  where
    plant = grid ! start
    go [] region = region
    go ((x, y) : stack) region = go (next ++ stack) (foldr S.insert region next)
      where
        next =
            [ cell
            | (dx, dy) <- [(-1, 0), (1, 0), (0, -1), (0, 1)]
            , let cell = (x + dx, y + dy)
            , inRange (bounds grid) cell
            , grid ! cell == plant
            , not (S.member cell region)
            ]

regions :: Grid -> [Points]
regions grid = go (indices grid) S.empty
  where
    go [] _ = []
    go (cell : rest) visited
        | S.member cell visited = go rest visited
        | otherwise = let region = dfs grid cell in region : go rest (S.union visited region)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid
        allRegions = regions grid

        part1Res = sum [S.size region * getPerimeter region | region <- allRegions]
        part2Res = sum [S.size region * getSides region | region <- allRegions]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
