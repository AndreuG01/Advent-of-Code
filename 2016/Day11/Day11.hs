import Data.Bits (shiftL, shiftR, (.&.), (.|.))
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', sort, tails)
import qualified Data.IntSet as IntSet
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- For each element, the floors of its generator and of its microchip
type Pairs = [(Int, Int)]

isSafe :: Pairs -> Bool
isSafe pairs = all (\(generator, chip) -> generator == chip || chip `notElem` generatorFloors) pairs
  where
    -- A chip away from its generator is fried if any other generator is there
    generatorFloors = map fst pairs

nextStates :: Int -> (Int, Pairs) -> [(Int, Pairs)]
nextStates numFloors (elevator, pairs) =
    [ (newFloor, newPairs)
    | newFloor <- [elevator - 1, elevator + 1]
    , newFloor >= 0 && newFloor < numFloors
    , (a : rest) <- tails items
    , b <- a : rest -- a == b carries a single item
    , let carried = [a, b]
          moveItem i (generator, chip) =
            ( if (i, 0) `elem` carried then newFloor else generator
            , if (i, 1) `elem` carried then newFloor else chip
            )
          newPairs = sort (zipWith moveItem [0 ..] pairs)
    , isSafe newPairs
    ]
  where
    -- Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
    items = [(i, kind) | (i, (generator, chip)) <- zip [0 :: Int ..] pairs, (kind, floor) <- [(0 :: Int, generator), (1, chip)], floor == elevator]

-- Elements are interchangeable, so the state only keeps the sorted pairs of
-- floors: this is what makes the search small enough. The key packs a state in one number
key :: (Int, Pairs) -> Int
key (elevator, pairs) = foldl' (\acc (generator, chip) -> acc `shiftL` 8 .|. generator `shiftL` 4 .|. chip) elevator pairs

minSteps :: Int -> Pairs -> Int
minSteps numFloors pairs = search 0 [start] (IntSet.singleton (key start))
  where
    start = (0, sort pairs)
    goal = (numFloors - 1, replicate (length pairs) (numFloors - 1, numFloors - 1))
    search steps frontier seen
        | null frontier = -1
        | goal `elem` frontier = steps
        | otherwise = search (steps + 1) next newSeen
      where
        (next, newSeen) = foldl' visit ([], seen) (concatMap (nextStates numFloors) frontier)
        visit (found, known) state
            | key state `IntSet.member` known = (found, known)
            | otherwise = (state : found, IntSet.insert (key state) known)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let floors = lines fileContent
        numFloors = length floors
        cleanWords line = words [if char `elem` ",." then ' ' else char | char <- line]
        found =
            [ (takeWhile (/= '-') name, (kind, floor))
            | (floor, line) <- zip [0 ..] floors
            , let ws = cleanWords line
            , (name, item) <- zip ws (drop 1 ws)
            , kind <- [0 | item == "generator"] ++ [1 | item == "microchip"]
            ]
        place (generator, chip) (kind, floor) = if kind == (0 :: Int) then (floor, chip) else (generator, floor)
        elements = Map.fromListWith (flip const) [(name, ()) | (name, _) <- found]
        pairs = [foldl' place (0, 0) [item | (other, item) <- found, other == name] | name <- Map.keys elements]

        part1Res = minSteps numFloors pairs
        -- Part 2: two more elements, with generator and chip on the first floor
        part2Res = minSteps numFloors (pairs ++ [(0, 0), (0, 0)])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
