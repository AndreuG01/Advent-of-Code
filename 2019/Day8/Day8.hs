import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.List (minimumBy)
import Data.Ord (comparing)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

font :: [(String, Char)]
font =
    [ (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C')
    , ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G')
    , ("#..##..######..##..##..#", 'H'), (".###..#...#...#...#..###", 'I'), ("..##...#...#...##..#.##.", 'J')
    , ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O')
    , ("###.#..##..####.#...#...", 'P'), ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S')
    , ("#..##..##..##..##..#.##.", 'U'), ("#...#....#.#..#...#...#.", 'Y'), ("####...#..#..#..#...####", 'Z')
    ]

-- Letters are 4 wide and 6 tall, with 1 empty column between them
readLetters :: [String] -> String
readLetters image =
    [ maybe '?' id (lookup shape font)
    | start <- [0, 5 .. length (head image) - 1]
    , let shape = concat [take 4 (drop start row ++ repeat '.') | row <- image]
    , '#' `elem` shape
    ]

chunksOf :: Int -> [a] -> [[a]]
chunksOf _ [] = []
chunksOf size values = take size values : chunksOf size (drop size values)

count :: Char -> String -> Int
count wanted = length . filter (== wanted)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The example image is 2x2, the real one 25x6
    let (width, height) = if length fileContent >= 150 then (25, 6) else (2, 2)
        layers = chunksOf (width * height) fileContent

        fewestZeros = minimumBy (comparing (count '0')) layers
        part1Res = count '1' fewestZeros * count '2' fewestZeros

        -- The first layer that isn't transparent (2) gives the colour of each pixel
        colour i = head [layer !! i | layer <- layers, layer !! i /= '2']
        pixels = [if colour i == '1' then '#' else '.' | i <- [0 .. width * height - 1]]
        part2Res = if height == 6 then readLetters (chunksOf width pixels) else "0"

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
