import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Array (Array, listArray, (!))
import Data.Char (isUpper)
import qualified Data.Map.Strict as Map
import qualified Data.Sequence as Seq
import qualified Data.Set as Set

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

type Cell = (Int, Int)

main :: IO ()
main = do
    [path] <- getArgs
    -- Not stripped on the left: the first lines start with spaces that matter
    lines' <- lines . dropWhileEnd (== '\n') <$> readFile path

    let height = length lines'
        width = maximum (map length lines')
        grid = listArray ((0, 0), (height - 1, width - 1)) (concat [line ++ replicate (width - length line) ' ' | line <- lines']) :: Array (Int, Int) Char
        at x y = grid ! (y, x)

        -- labels[name] = the open cells next to that label, read once from the first letter
        found =
            [ (name, cell)
            | y <- [0 .. height - 1]
            , x <- [0 .. width - 1]
            , isUpper (at x y)
            , (name, cell) <- take 1 (horizontal x y ++ vertical x y)
            ]
        horizontal x y
            | x + 1 < width && isUpper (at (x + 1) y) =
                [([at x y, at (x + 1) y], if x + 2 < width && at (x + 2) y == '.' then (x + 2, y) else (x - 1, y))]
            | otherwise = []
        vertical x y
            | y + 1 < height && isUpper (at x (y + 1)) =
                [([at x y, at x (y + 1)], if y + 2 < height && at x (y + 2) == '.' then (x, y + 2) else (x, y - 1))]
            | otherwise = []
        labels = Map.fromListWith (\new old -> old ++ new) [(name, [cell]) | (name, cell) <- found]

        isOuter (x, y) = x == 2 || y == 2 || x == width - 3 || y == height - 3
        change cell = if isOuter cell then -1 else 1

        -- portals[cell] = (where it leads, how the level changes)
        portals = Map.fromList (concat [[(first, (second, change first)), (second, (first, change second))] | [first, second] <- Map.elems labels])

        start = head (labels Map.! "AA")
        end = head (labels Map.! "ZZ")

        shortestPath recursive = go (Set.singleton (start, 0 :: Int)) (Seq.singleton (start, 0, 0))
          where
            go seen queue = case Seq.viewl queue of
                Seq.EmptyL -> 0 :: Int
                (cell@(x, y), level, steps) Seq.:< rest
                    | cell == end && level == 0 -> steps
                    | otherwise ->
                        let walks = [((nx, ny), level) | (nx, ny) <- [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)], at nx ny == '.']
                            jumps = case Map.lookup cell portals of
                                Nothing -> []
                                Just (target, levelChange)
                                    | not recursive -> [(target, 0)]
                                    | 0 <= level + levelChange && level + levelChange <= Map.size portals -> [(target, level + levelChange)]
                                    | otherwise -> []
                            step (known, pending) state
                                | Set.member state known = (known, pending)
                                | otherwise = (Set.insert state known, pending Seq.|> (fst state, snd state, steps + 1))
                            (newSeen, newQueue) = foldl step (seen, rest) (walks ++ jumps)
                         in go newSeen newQueue

        part1Res = shortestPath False
        part2Res = shortestPath True

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
