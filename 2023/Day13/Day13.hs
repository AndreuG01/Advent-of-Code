import Data.List (find, transpose)
import Data.Maybe (fromMaybe, listToMaybe)
import System.Environment (getArgs)

type Pattern = [String]

type Reflection = (Maybe Int, Maybe Int) -- (vertical, horizontal)

-- Groups of lines separated by empty lines
paragraphs :: [String] -> [[String]]
paragraphs ls = case break null ls of
    (block, []) -> [block]
    (block, _ : rest) -> block : paragraphs rest

-- Every row reads the same on both sides of the line after col
verticalReflection :: Pattern -> Int -> Bool
verticalReflection pattern col = all mirrored pattern
  where
    mirrored row = and (zipWith (==) (reverse (take (col + 1) row)) (drop (col + 1) row))

findReflection :: Pattern -> Maybe Int -> Maybe Int
findReflection pattern avoid = find (\col -> Just col /= avoid && verticalReflection pattern col) [0 .. length (head pattern) - 2]

processPattern :: Pattern -> Reflection -> Reflection
processPattern pattern (avoidVert, avoidHor) = (findReflection pattern avoidVert, findReflection (transpose pattern) avoidHor)

computeScore :: Reflection -> Int
computeScore (Just vert, _) = vert + 1
computeScore (Nothing, Just hor) = (hor + 1) * 100
computeScore _ = 0

processPattern2 :: Pattern -> Int
processPattern2 pattern = fromMaybe 0 (listToMaybe scores)
  where
    pat = processPattern pattern (Nothing, Nothing)
    scores =
        [ computeScore pat2
        | i <- [0 .. length pattern - 1]
        , j <- [0 .. length (head pattern) - 1]
        , let pat2 = processPattern (smudge i j) pat
        , pat2 /= (Nothing, Nothing)
        ]
    flipTile c = if c == '.' then '#' else '.'
    smudge i j = [if row == i then [if col == j then flipTile c else c | (col, c) <- zip [0 ..] line] else line | (row, line) <- zip [0 ..] pattern]

main :: IO ()
main = do
    [path] <- getArgs
    patterns <- paragraphs . lines <$> readFile path

    let part1Res = sum [computeScore (processPattern pattern (Nothing, Nothing)) | pattern <- patterns]
        part2Res = sum (map processPattern2 patterns)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
