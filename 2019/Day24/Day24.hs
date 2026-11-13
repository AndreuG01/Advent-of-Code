import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import qualified Data.Map.Strict as Map
import Data.Set (Set)
import qualified Data.Set as Set

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

type Bug = (Int, Int, Int)

flatNeighbours :: Bug -> [Bug]
flatNeighbours (x, y, level) = [cell | cell@(cx, cy, _) <- [(x + 1, y, level), (x - 1, y, level), (x, y + 1, level), (x, y - 1, level)], 0 <= cx && cx < 5 && 0 <= cy && cy < 5]

recursiveNeighbours :: Bug -> [Bug]
recursiveNeighbours (x, y, level) = concatMap towards [(1, 0), (-1, 0), (0, 1), (0, -1)]
  where
    towards (dx, dy)
        -- Out of this grid: the tile next to the centre, one level up
        | nx < 0 || nx > 4 || ny < 0 || ny > 4 = [(2 + dx, 2 + dy, level - 1)]
        -- Into the centre: the whole facing edge, one level down
        | (nx, ny) == (2, 2) =
            [ if dx /= 0 then (if dx == 1 then 0 else 4, i, level + 1) else (i, if dy == 1 then 0 else 4, level + 1)
            | i <- [0 .. 4]
            ]
        | otherwise = [(nx, ny, level)]
      where
        nx = x + dx
        ny = y + dy

step :: (Bug -> [Bug]) -> Set Bug -> Set Bug
step neighbours bugs = Map.keysSet (Map.filterWithKey alive counts)
  where
    counts = Map.fromListWith (+) [(cell, 1 :: Int) | bug <- Set.toList bugs, cell <- neighbours bug]
    alive cell count = count == 1 || (count == 2 && not (Set.member cell bugs))

biodiversity :: Set Bug -> Int
biodiversity bugs = sum [2 ^ (y * 5 + x) | (x, y, _) <- Set.toList bugs]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let bugs = Set.fromList [(x, y, 0) | (y, line) <- zip [0 ..] (lines fileContent), (x, char) <- zip [0 ..] line, char == '#']

        firstRepeat seen state
            | Set.member (biodiversity state) seen = biodiversity state
            | otherwise = firstRepeat (Set.insert (biodiversity state) seen) (step flatNeighbours state)
        part1Res = firstRepeat Set.empty bugs

        withoutCentre = Set.filter (\(x, y, _) -> (x, y) /= (2, 2)) bugs
        part2Res = Set.size (iterate (step recursiveNeighbours) withoutCentre !! 200)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
