import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Hexagons fit in a normal grid if ne and sw are diagonals of it
directions :: [(String, (Int, Int))]
directions = [("e", (1, 0)), ("w", (-1, 0)), ("ne", (1, -1)), ("nw", (0, -1)), ("se", (0, 1)), ("sw", (-1, 1))]

findTile :: String -> (Int, Int)
findTile = go (0, 0)
  where
    go tile [] = tile
    go (x, y) line@(char : _) =
        -- n and s always go with the next letter
        let step = take (if char `elem` "ns" then 2 else 1) line
            Just (dX, dY) = lookup step directions
         in go (x + dX, y + dY) (drop (length step) line)

flipTile :: Set.Set (Int, Int) -> (Int, Int) -> Set.Set (Int, Int)
flipTile black tile
    | Set.member tile black = Set.delete tile black
    | otherwise = Set.insert tile black

-- Only the black tiles are stored, and each one adds 1 to its neighbours
day :: Set.Set (Int, Int) -> Set.Set (Int, Int)
day black = Map.keysSet (Map.filterWithKey stays counts)
  where
    counts = Map.fromListWith (+) [((x + dX, y + dY), 1 :: Int) | (x, y) <- Set.toList black, (_, (dX, dY)) <- directions]
    stays tile count = count == 2 || (count == 1 && Set.member tile black)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let black = foldl' flipTile Set.empty (map findTile (lines fileContent))
        part1Res = Set.size black
        part2Res = Set.size (iterate day black !! 100)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
