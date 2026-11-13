import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

-- The screen shows letters 4 wide and 6 tall, with 1 empty column between them
font :: Map.Map String Char
font =
    Map.fromList
        [ (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B')
        , (".##.#..##...#...#..#.##.", 'C'), ("#####...###.#...#...####", 'E')
        , ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G')
        , ("#..##..######..##..##..#", 'H'), ("..##...#...#...##..#.##.", 'J')
        , ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L')
        , (".##.#..##..##..##..#.##.", 'O'), ("###.#..##..####.#...#...", 'P')
        , ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S')
        , ("#..##..##..##..##..#.##.", 'U'), ("####...#..#..#..#...####", 'Z')
        ]

-- The register during every cycle, in order
registerValues :: Int -> [[String]] -> [Int]
registerValues _ [] = []
registerValues register (["addx", value] : rest) = register : register : registerValues (register + read value) rest
registerValues register (_ : rest) = register : registerValues register rest

readLetters :: Set.Set (Int, Int) -> String
readLetters lit = [Map.findWithDefault '?' (shape start) font | start <- [0, 5 .. 35]]
  where
    shape start = [if Set.member (row, column) lit then '#' else '.' | row <- [0 .. 5], column <- [start .. start + 3]]

main :: IO ()
main = do
    [path] <- getArgs
    instructions <- map words . filter (not . null) . lines <$> readFile path

    let cycles = zip [1 ..] (registerValues 1 instructions) :: [(Int, Int)]
        part1Res = sum [cycle * register | (cycle, register) <- cycles, cycle >= 20, (cycle - 20) `mod` 40 == 0]
        lit = Set.fromList [((cycle - 1) `div` 40 `mod` 6, column) | (cycle, register) <- cycles, let column = (cycle - 1) `mod` 40, abs (column - register) <= 1]
        part2Res = readLetters lit

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
