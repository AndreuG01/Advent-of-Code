import Data.List (foldl')
import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

-- Every elf as one number, with room for the elves to spread in every direction
key :: Int -> Int -> Int
key r c = (r + 2048) * 4096 + (c + 2048)

position :: Int -> (Int, Int)
position k = (k `div` 4096 - 2048, k `mod` 4096 - 2048)

-- N, S, W, E, each with the three positions it needs free
directions :: [[(Int, Int)]]
directions =
    [ [(-1, -1), (-1, 0), (-1, 1)]
    , [(1, -1), (1, 0), (1, 1)]
    , [(-1, -1), (0, -1), (1, -1)]
    , [(-1, 1), (0, 1), (1, 1)]
    ]

around :: [(Int, Int)]
around = [(i, j) | i <- [-1, 0, 1], j <- [-1, 0, 1], i /= 0 || j /= 0]

-- Plays one round. Returns if any elf moved, and where the elves are now.
playRound :: Int -> IntSet.IntSet -> (Bool, IntSet.IntSet)
playRound roundNum elves = (not (null moves), foldl' move elves moves)
  where
    anyElf (row, column) positions = any (\(i, j) -> IntSet.member (key (row + i) (column + j)) elves) positions
    propose elf =
        let (row, column) = position elf
            free = [d | k <- [0 .. 3], let d = directions !! ((roundNum + k) `mod` 4), not (anyElf (row, column) d)]
         in if not (anyElf (row, column) around) || null free
                then []
                else let (i, j) = head free !! 1 in [(key (row + i) (column + j), [elf])]
    proposals = IntMap.fromListWith (++) (concatMap propose (IntSet.toList elves))
    moves = [(elf, target) | (target, [elf]) <- IntMap.toList proposals]
    move set (elf, target) = IntSet.insert target (IntSet.delete elf set)

emptyTiles :: IntSet.IntSet -> Int
emptyTiles elves = (maximum rows - minimum rows + 1) * (maximum columns - minimum columns + 1) - IntSet.size elves
  where
    positions = map position (IntSet.toList elves)
    rows = map fst positions
    columns = map snd positions

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let elves = IntSet.fromList [key row column | (row, line) <- zip [0 ..] fileContent, (column, char) <- zip [0 ..] line, char == '#']
        play roundNum current part1 =
            let (moved, next) = playRound roundNum current
                roundNum' = roundNum + 1
                part1' = if roundNum' == 10 then emptyTiles next else part1
             in if not moved then (part1, roundNum + 1) else play roundNum' next part1'
        (part1Res, part2Res) = play 0 elves 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
