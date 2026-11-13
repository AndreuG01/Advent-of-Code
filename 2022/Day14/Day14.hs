import Data.Char (isDigit)
import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

-- Every position as one number, as y is always small
key :: Int -> Int -> Int
key x y = x * 1024 + y

numbers :: String -> [Int]
numbers = map read . words . map (\c -> if isDigit c then c else ' ')

pairs :: [Int] -> [(Int, Int)]
pairs (x : y : rest) = (x, y) : pairs rest
pairs _ = []

main :: IO ()
main = do
    [path] <- getArgs
    paths <- map (pairs . numbers) . filter (not . null) . lines <$> readFile path

    let segments = concat [zip p (tail p) | p <- paths]
        rockCells = [(x, y) | ((x1, y1), (x2, y2)) <- segments, x <- [min x1 x2 .. max x1 x2], y <- [min y1 y2 .. max y1 y2]]
        rocks = IntSet.fromList [key x y | (x, y) <- rockCells]
        lowest = maximum (map snd rockCells)

        -- The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
        maxY = lowest + 1

        -- Drops one unit of sand from 500,0. Returns where it stops.
        dropSand blocked = go 500 0
          where
            free x y = not (IntSet.member (key x y) blocked)
            go x y
                | y >= maxY = (x, y)
                | free x (y + 1) = go x (y + 1)
                | free (x - 1) (y + 1) = go (x - 1) (y + 1)
                | free (x + 1) (y + 1) = go (x + 1) (y + 1)
                | otherwise = (x, y)

        -- Part 1 ends with the first sand passing every rock
        part1 blocked count =
            let (x, y) = dropSand blocked
             in if y >= maxY then count else part1 (IntSet.insert (key x y) blocked) (count + 1)
        part2 blocked count =
            let (x, y) = dropSand blocked
             in if (x, y) == (500, 0) then count + 1 else part2 (IntSet.insert (key x y) blocked) (count + 1)

        part1Res = part1 rocks (0 :: Int)
        part2Res = part2 rocks (0 :: Int)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
