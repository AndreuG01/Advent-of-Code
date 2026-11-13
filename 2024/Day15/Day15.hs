import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', nub)
import qualified Data.Map.Strict as M
import qualified Data.Set as S
import System.Environment (getArgs)

type Pos = (Int, Int)

-- Every cell holds a wall or the index of the box on it; empty cells are missing
wall :: Int
wall = -2

data Warehouse = Warehouse {robot :: Pos, cells :: M.Map Pos Int, boxes :: M.Map Int [Pos]}

offset :: Char -> Pos
offset '<' = (0, -1)
offset '^' = (-1, 0)
offset '>' = (0, 1)
offset _ = (1, 0)

-- Every box pushed by the first one or by another pushed box, unless one of them hits a wall
pushed :: Warehouse -> Pos -> Int -> Maybe [Int]
pushed warehouse (dx, dy) first = go [first] (S.singleton first) [first]
  where
    go [] _ updateBoxes = Just updateBoxes
    go (box : queue) seen updateBoxes
        | Just wall `elem` touching = Nothing
        | otherwise = go (queue ++ new) (foldr S.insert seen new) (updateBoxes ++ new)
      where
        touching = [M.lookup (x + dx, y + dy) (cells warehouse) | (x, y) <- boxes warehouse M.! box]
        new = nub [other | Just other <- touching, not (S.member other seen)]

move :: Warehouse -> Char -> Warehouse
move warehouse direction = case M.lookup next (cells warehouse) of
    Nothing -> warehouse {robot = next}
    Just tile
        | tile == wall -> warehouse
        | otherwise -> case pushed warehouse (dx, dy) tile of
            Nothing -> warehouse
            Just updateBoxes ->
                let moved = M.fromList [(box, [(x + dx, y + dy) | (x, y) <- boxes warehouse M.! box]) | box <- updateBoxes]
                    cleared = foldl' (flip M.delete) (cells warehouse) (concat [boxes warehouse M.! box | box <- updateBoxes])
                    filled = foldl' (\current (box, positions) -> foldl' (\c pos -> M.insert pos box c) current positions) cleared (M.toList moved)
                 in Warehouse next filled (M.union moved (boxes warehouse))
  where
    (dx, dy) = offset direction
    (x, y) = robot warehouse
    next = (x + dx, y + dy)

-- Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
simulate :: [String] -> String -> Int -> Int
simulate grid movements width = sum [x * 100 + y | ((x, y) : _) <- M.elems (boxes final)]
  where
    tiles = [((x, y * width), tile) | (x, row) <- zip [0 ..] grid, (y, tile) <- zip [0 ..] row]
    (start : _) = [pos | (pos, '@') <- tiles] ++ [(0, 0)]
    boxList = zip [0 ..] [[(x, y + i) | i <- [0 .. width - 1]] | ((x, y), 'O') <- tiles]
    walls = [((x, y + i), wall) | ((x, y), '#') <- tiles, i <- [0 .. width - 1]]
    initial = Warehouse start (M.fromList (walls ++ [(pos, box) | (box, positions) <- boxList, pos <- positions])) (M.fromList boxList)
    final = foldl' move initial movements

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let (grid, rest) = break null fileContent
        movements = concat rest

    putStrLn ("Part 1 res: " ++ show (simulate grid movements 1))
    putStrLn ("Part 2 res: " ++ show (simulate grid movements 2))
