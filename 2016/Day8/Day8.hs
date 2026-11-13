import Data.Char (isSpace)
import Data.List (dropWhileEnd, isInfixOf, isPrefixOf, transpose)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Screen = [[Bool]]

-- The screen shows letters 5 columns wide, the last one usually empty
font :: Map.Map String Char
font =
    Map.fromList
        [ (".##..#..#.#..#.####.#..#.#..#.", 'A')
        , ("###..#..#.###..#..#.#..#.###..", 'B')
        , (".##..#..#.#....#....#..#..##..", 'C')
        , ("####.#....###..#....#....####.", 'E')
        , ("####.#....###..#....#....#....", 'F')
        , (".##..#..#.#....#.##.#..#..###.", 'G')
        , ("#..#.#..#.####.#..#.#..#.#..#.", 'H')
        , (".###...#....#....#....#...###.", 'I')
        , ("..##....#....#....#.#..#..##..", 'J')
        , ("#..#.#.#..##...#.#..#.#..#..#.", 'K')
        , ("#....#....#....#....#....####.", 'L')
        , (".##..#..#.#..#.#..#.#..#..##..", 'O')
        , ("###..#..#.#..#.###..#....#....", 'P')
        , ("###..#..#.#..#.###..#.#..#..#.", 'R')
        , (".###.#....#.....##.....#.###..", 'S')
        , ("#..#.#..#.#..#.#..#.#..#..##..", 'U')
        , ("#...##...#.#.#...#....#....#..", 'Y')
        , ("####....#...#...#...#....####.", 'Z')
        ]

rect :: Int -> Int -> Screen -> Screen
rect wide tall screen = [[lit || (row < tall && col < wide) | (col, lit) <- zip [0 ..] line] | (row, line) <- zip [0 ..] screen]

rotate :: Int -> [a] -> [a]
rotate by items = [items !! ((i - by) `mod` length items) | i <- [0 .. length items - 1]]

rotateRow :: Int -> Int -> Screen -> Screen
rotateRow index by screen = [if row == index then rotate by line else line | (row, line) <- zip [0 ..] screen]

rotateColumn :: Int -> Int -> Screen -> Screen
rotateColumn index by = transpose . rotateRow index by . transpose

apply :: Screen -> String -> Screen
apply screen line = case words line of
    -- e.g. "rect 3x2"
    ["rect", size] -> let [wide, tall] = splitOn "x" size in rect (read wide) (read tall) screen
    -- e.g. "rotate row y=0 by 4"
    ["rotate", "row", index, _, by] -> rotateRow (read (drop 2 index)) (read by) screen
    -- e.g. "rotate column x=1 by 1"
    [_, _, index, _, by] -> rotateColumn (read (drop 2 index)) (read by) screen
    _ -> screen

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The example uses a smaller screen
    let (width, height) = if "example" `isInfixOf` path then (7, 3) else (50, 6)
        screen = foldl apply (replicate height (replicate width False)) (lines fileContent)
        part1Res = length (filter id (concat screen))
        shapes = [concat [[if lit then '#' else '.' | lit <- take 5 (drop start line)] | line <- screen] | start <- [0, 5 .. width - 5]]
        part2Res = [Map.findWithDefault '?' shape font | shape <- shapes]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: String -> String -> [String]
splitOn separator text = go [] text
  where
    go current rest
        | separator `isPrefixOf` rest = reverse current : go [] (drop (length separator) rest)
        | null rest = [reverse current]
        | otherwise = go (head rest : current) (tail rest)
