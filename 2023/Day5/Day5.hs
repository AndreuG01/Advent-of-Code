import System.Environment (getArgs)

type Mapping = (Int, Int, Int) -- destination start, source start, length

type Range = (Int, Int) -- [start, end)

-- Groups of lines separated by empty lines
paragraphs :: [String] -> [[String]]
paragraphs ls = case break null ls of
    (block, []) -> [block]
    (block, _ : rest) -> block : paragraphs rest

seedLocation :: [[Mapping]] -> Int -> Int
seedLocation maps seed = foldl move seed maps
  where
    move value currMap = case [destination - source | (destination, source, len) <- currMap, source <= value, value < source + len] of
        (shift : _) -> value + shift
        [] -> value

-- Cut every range into the pieces each mapping moves. Whatever no mapping
-- touches stays where it is
mapRanges :: [Range] -> [Mapping] -> [Range]
mapRanges ranges currMap = moved ++ remaining
  where
    (moved, remaining) = foldl applyMapping ([], ranges) currMap
    applyMapping (done, todo) (destination, source, len) =
        let pieces = map cut todo
            cut (start, end)
                | overlapStart >= overlapEnd = ([], [(start, end)])
                | otherwise =
                    ( [(overlapStart + destination - source, overlapEnd + destination - source)]
                    , [(start, overlapStart) | start < overlapStart] ++ [(overlapEnd, end) | overlapEnd < end]
                    )
              where
                overlapStart = max start source
                overlapEnd = min end (source + len)
         in (done ++ concatMap fst pieces, concatMap snd pieces)

pairs :: [Int] -> [Range]
pairs (start : len : rest) = (start, start + len) : pairs rest
pairs _ = []

main :: IO ()
main = do
    [path] <- getArgs
    (seedsBlock : mapBlocks) <- paragraphs . lines <$> readFile path

    let seeds = map read (tail (words (head seedsBlock))) :: [Int]
        maps = [[(a, b, c) | line <- tail block, let [a, b, c] = map read (words line)] | block <- mapBlocks]

        part1Res = minimum (map (seedLocation maps) seeds)

        -- Part 2: the seeds line is made of (start, length) pairs
        part2Res = minimum (map fst (foldl mapRanges (pairs seeds) maps))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
