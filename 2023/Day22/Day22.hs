import Data.Array
import qualified Data.IntSet as IntSet
import Data.List (foldl', nub, sortOn)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

splitOnAny :: String -> String -> [String]
splitOnAny seps text = case break (`elem` seps) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOnAny seps rest

main :: IO ()
main = do
    [path] <- getArgs
    unsorted <- map (map read . splitOnAny ",~") . lines <$> readFile path

    -- Lowest bricks first, so each one falls onto bricks that have already settled
    let bricks = sortOn (\brick -> min (brick !! 2) (brick !! 5)) unsorted :: [[Int]]
        numBricks = length bricks

        -- heights: (x, y) -> (height of the highest cube, brick it belongs to)
        -- held: (brick, bricks that hold it)
        settle (heights, held) (i, [x1, y1, z1, x2, y2, z2]) =
            let columns = [(x, y) | x <- [min x1 x2 .. max x1 x2], y <- [min y1 y2 .. max y1 y2]]
                floor = maximum (0 : [height | column <- columns, Just (height, _) <- [Map.lookup column heights]])
                below = nub [brick | column <- columns, Just (height, brick) <- [Map.lookup column heights], height == floor]
                top = floor + abs (z2 - z1) + 1
             in (foldl' (\current column -> Map.insert column (top, i) current) heights columns, (i, below) : held)
        settle state _ = state
        (_, heldList) = foldl' settle (Map.empty, []) (zip [0 ..] bricks)

        supportedBy = array (0, numBricks - 1) heldList -- supportedBy ! i = bricks that hold brick i
        supports = accumArray (flip (:)) [] (0, numBricks - 1) [(below, i) | (i, belows) <- heldList, below <- belows] -- supports ! i = bricks that brick i holds

        -- A brick is safe if everything it holds has another support
        part1Res = length [i | i <- [0 .. numBricks - 1], all (\brick -> length (supportedBy ! brick) > 1) (supports ! i)]

        -- Part 2: bricks are in falling order, so one pass finds everything that falls
        falling i = IntSet.size (foldl' fall (IntSet.singleton i) [i + 1 .. numBricks - 1]) - 1
        fall fallen j
            | not (null (supportedBy ! j)) && all (`IntSet.member` fallen) (supportedBy ! j) = IntSet.insert j fallen
            | otherwise = fallen
        part2Res = sum (map falling [0 .. numBricks - 1])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
