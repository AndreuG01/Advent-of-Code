import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as S
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Char

-- Every 9 reached from (x, y), once per path that reaches it
findAllPaths :: Grid -> (Int, Int) -> [(Int, Int)]
findAllPaths grid (x, y)
    | grid ! (x, y) == '9' = [(x, y)]
    | otherwise =
        concat
            [ findAllPaths grid next
            | (dx, dy) <- [(-1, 0), (1, 0), (0, -1), (0, 1)]
            , let next = (x + dx, y + dy)
            , inRange (bounds grid) next
            , fromEnum (grid ! next) - fromEnum (grid ! (x, y)) == 1
            ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid
        trails = [findAllPaths grid cell | (cell, '0') <- assocs grid]

        part1Res = sum (map (S.size . S.fromList) trails)
        part2Res = sum (map length trails)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
