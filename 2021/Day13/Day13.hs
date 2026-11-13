import qualified Data.Map as Map
import Data.Maybe (fromMaybe, mapMaybe)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Paper = Set.Set (Int, Int)

font :: Map.Map String Char
font =
    Map.fromList
        [ (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C')
        , ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G')
        , ("#..##..######..##..##..#", 'H'), ("..##...#...#...##..#.##.", 'J'), ("#..##.#.##..#.#.#.#.#..#", 'K')
        , ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O'), ("###.#..##..####.#...#...", 'P')
        , ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S'), ("#..##..##..##..##..#.##.", 'U')
        , ("####...#..#..#..#...####", 'Z')
        ]

-- The dots past the fold line go to their mirror position; the ones on the line disappear
foldPaper :: (Char, Int) -> Paper -> Paper
foldPaper (axis, foldCoordinate) = Set.fromList . mapMaybe move . Set.toList
  where
    mirror value
        | value < foldCoordinate = Just value
        | value == foldCoordinate || 2 * foldCoordinate - value < 0 = Nothing
        | otherwise = Just (2 * foldCoordinate - value)
    move (column, row)
        | axis == 'y' = (\newRow -> (column, newRow)) <$> mirror row
        | otherwise = (\newColumn -> (newColumn, row)) <$> mirror column

readLetters :: Int -> Paper -> String
readLetters width paper =
    -- The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
    [ fromMaybe '?' (Map.lookup shape font)
    | start <- [0, 5 .. width - 4]
    , let shape = [if Set.member (column, row) paper then '#' else '.' | row <- [0 .. 5], column <- [start .. start + 3]]
    , '#' `elem` shape
    ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    -- A white line separates the coordinates and the fold instructions
    let (pointLines, _ : foldLines) = break null fileContent
        allPoints = [read ("(" ++ line ++ ")") | line <- pointLines] :: [(Int, Int)]
        foldPoints = [(axis, read value) | line <- foldLines, let axis : '=' : value = last (words line)]
        paper = Set.fromList allPoints
        width = maximum (map fst allPoints) + 1
        folded = tail (scanl (flip foldPaper) paper foldPoints)

        part1Res = Set.size (head folded)
        part2Res = readLetters width (last folded)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
