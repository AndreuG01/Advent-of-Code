import Data.Char (isSpace)
import Data.List (dropWhileEnd, tails)
import qualified Data.Map.Strict as M
import qualified Data.Set as S
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let maxX = length fileContent - 1
        maxY = maximum (map length fileContent) - 1
        inBounds (x, y) = x >= 0 && x <= maxX && y >= 0 && y <= maxY
        antennas = M.fromListWith (flip (++)) [(char, [(x, y)]) | (x, row) <- zip [0 ..] fileContent, (y, char) <- zip [0 ..] row, char /= '.']
        numGenerate = length fileContent

        pairs = [(a, b) | vals <- M.elems antennas, a : rest <- tails vals, b <- rest]
        antinodes1 =
            S.fromList
                [ node
                | ((x1, y1), (x2, y2)) <- pairs
                , let (offsetX, offsetY) = (x2 - x1, y2 - y1)
                , node <- [(x1 - offsetX, y1 - offsetY), (x2 + offsetX, y2 + offsetY)]
                , inBounds node
                ]
        antinodes2 =
            S.fromList
                [ node
                | ((x1, y1), (x2, y2)) <- pairs
                , let (offsetX, offsetY) = (x2 - x1, y2 - y1)
                , t <- [0 .. numGenerate - 1]
                , node <- [(x1 - offsetX * t, y1 - offsetY * t), (x2 + offsetX * t, y2 + offsetY * t)]
                , inBounds node
                ]

    putStrLn ("Part 1 res: " ++ show (S.size antinodes1))
    putStrLn ("Part 2 res: " ++ show (S.size antinodes2))
