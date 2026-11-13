import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', minimumBy, sortOn)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import Data.Ord (comparing)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

data Unit = Unit {kind :: Char, pos :: Int, attack :: Int, hp :: Int}

-- A position is row * width + column, so comparing them is comparing in reading order
neighbours :: Int -> Int -> [Int]
neighbours width p = [p - width, p - 1, p + 1, p + width] -- also in reading order

distancesFrom :: Int -> (Int -> Bool) -> Int -> IntMap.IntMap Int
distancesFrom width blocked start = go [start] (IntMap.singleton start 0)
  where
    go [] distances = distances
    go frontier distances =
        let step (next, ds) curr =
                foldl'
                    (\(n, d) p -> if blocked p || IntMap.member p d then (n, d) else (p : n, IntMap.insert p (d IntMap.! curr + 1) d))
                    (next, ds)
                    (neighbours width curr)
            (next', distances') = foldl' step ([], distances) frontier
         in go (reverse next') distances'

-- The new position of the unit
move :: Int -> UArray Int Bool -> IntSet.IntSet -> Unit -> [Unit] -> Int
move width walls occupied unit enemies
    | any (\enemy -> pos enemy `elem` around) enemies = pos unit
    | null reachable = pos unit
    | otherwise = step
  where
    around = neighbours width (pos unit)
    blocked p = walls ! p || IntSet.member p occupied
    inRange = [p | enemy <- enemies, p <- neighbours width (pos enemy), not (blocked p)]

    distances = distancesFrom width blocked (pos unit)
    reachable = [(d, p) | p <- inRange, Just d <- [IntMap.lookup p distances]]

    -- Nearest square, the first in reading order if tied
    (_, chosen) = minimum reachable

    -- The first step in reading order among those on a shortest path
    back = distancesFrom width blocked chosen
    (_, step) = minimum [(d, p) | p <- around, Just d <- [IntMap.lookup p back]]

-- Returns (outcome, whether any elf died)
battle :: [String] -> Int -> (Int, Bool)
battle rows elfAttack = go 0 initial
  where
    width = length (rows !! 0)
    cells = zip [0 ..] (concat rows)
    walls = listArray (0, length cells - 1) [cell == '#' | (_, cell) <- cells] :: UArray Int Bool
    initial = IntMap.fromList (zip [0 ..] [Unit cell p (if cell == 'E' then elfAttack else 3) 200 | (p, cell) <- cells, cell `elem` "EG"])
    numElves = IntMap.size (IntMap.filter ((== 'E') . kind) initial)

    go rounds units =
        let order = map fst (sortOn (pos . snd) (IntMap.toList units))
            occupied = IntSet.fromList (map pos (IntMap.elems units))
         in turns rounds order units occupied

    turns rounds [] units _ = go (rounds + 1) (IntMap.filter ((> 0) . hp) units)
    turns rounds (unitId : rest) units occupied
        | hp unit <= 0 = turns rounds rest units occupied
        | null enemies =
            let alive = filter ((> 0) . hp) (IntMap.elems units)
                elvesAlive = length (filter ((== 'E') . kind) alive)
             in (rounds * sum (map hp alive), elvesAlive < numElves)
        | otherwise = turns rounds rest units'' occupied''
      where
        unit = units IntMap.! unitId
        enemies = [other | other <- IntMap.elems units, kind other /= kind unit, hp other > 0]

        newPos = move width walls occupied unit enemies
        occupied' = IntSet.insert newPos (IntSet.delete (pos unit) occupied)
        unit' = unit {pos = newPos}
        units' = IntMap.insert unitId unit' units

        around = neighbours width newPos
        targets = [(i, other) | (i, other) <- IntMap.toList units', kind other /= kind unit, hp other > 0, pos other `elem` around]
        (units'', occupied'') = case targets of
            [] -> (units', occupied')
            _ ->
                let (targetId, target) = minimumBy (comparing (\(_, t) -> (hp t, pos t))) targets
                    target' = target {hp = hp target - attack unit}
                    freed = if hp target' <= 0 then IntSet.delete (pos target) occupied' else occupied'
                 in (IntMap.insert targetId target' units', freed)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let rows = lines fileContent
        (part1Res, _) = battle rows 3

        -- The lowest attack power that lets the elves win without losses
        (part2Res : _) = [outcome | elfAttack <- [4 ..], let (outcome, elfDied) = battle rows elfAttack, not elfDied]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
