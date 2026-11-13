import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- Square n is the last one of ring r when n = (2r + 1)^2
distanceToCentre :: Int -> Int
distanceToCentre target
    | ring == 0 = 0
    | otherwise = ring + min offset (side - offset)
  where
    ring = head [r | r <- [0 ..], (2 * r + 1) ^ 2 >= target]
    -- Within a ring, the distance to the middle of a side repeats every 2r squares
    side = 2 * ring
    offset = (target - (2 * ring - 1) ^ 2 - ring) `mod` side

-- Walk the spiral: the side length grows by one every two turns
spiralMoves :: [(Int, Int)]
spiralMoves = concat (zipWith replicate sides (cycle [(1, 0), (0, 1), (-1, 0), (0, -1)]))
  where
    sides = concatMap (\side -> [side, side]) [1 ..]

firstLarger :: Int -> Int
firstLarger target = walk (Map.singleton (0, 0) 1) (0, 0) spiralMoves
  where
    walk values (x, y) ((dx, dy) : moves)
        | total > target = total
        | otherwise = walk (Map.insert place total values) place moves
      where
        place = (x + dx, y + dy)
        total =
            sum
                [ Map.findWithDefault 0 (fst place + i, snd place + j) values
                | i <- [-1, 0, 1]
                , j <- [-1, 0, 1]
                ]

main :: IO ()
main = do
    [path] <- getArgs
    target <- read <$> readFile path

    putStrLn ("Part 1 res: " ++ show (distanceToCentre target))
    putStrLn ("Part 2 res: " ++ show (firstLarger target))
