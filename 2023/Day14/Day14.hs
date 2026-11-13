import Data.List (transpose)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Grid = [String]

-- Rolls the rocks of a row to its start, stopping at the cube rocks
tiltRow :: String -> String
tiltRow [] = []
tiltRow ('#' : rest) = '#' : tiltRow rest
tiltRow row = replicate rocks 'O' ++ replicate (length section - rocks) '.' ++ tiltRow rest
  where
    (section, rest) = break (== '#') row
    rocks = length (filter (== 'O') section)

tiltNorth :: Grid -> Grid
tiltNorth = transpose . map tiltRow . transpose

-- Clockwise: after this, the old west side is the new north side
rotate :: Grid -> Grid
rotate = map reverse . transpose

totalLoad :: Grid -> Int
totalLoad grid = sum [length (filter (== 'O') row) * (length grid - i) | (i, row) <- zip [0 ..] grid]

-- North, west, south and east
spinCycle :: Grid -> Grid
spinCycle grid = iterate (rotate . tiltNorth) grid !! 4

-- The platform ends up repeating itself, so only the position in the loop matters
loadAfter :: Int -> Grid -> Int
loadAfter totalCycles = go Map.empty [] 0
  where
    go seen loads cycle grid = case Map.lookup grid seen of
        Just start ->
            let loopLength = cycle - start
             in reverse loads !! (start + (totalCycles - start) `mod` loopLength)
        Nothing -> go (Map.insert grid cycle seen) (totalLoad grid : loads) (cycle + 1) (spinCycle grid)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let part1Res = totalLoad (tiltNorth fileContent)
        part2Res = loadAfter 1000000000 fileContent

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
