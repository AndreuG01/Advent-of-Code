import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

type Area = UArray (Int, Int) Char

minutes :: Int
minutes = 1000000000

nextMinute :: Area -> Area
nextMinute area = listArray (bounds area) [next p | p <- range (bounds area)]
  where
    (_, (maxY, maxX)) = bounds area
    next (y, x) =
        let around = [area ! (j, i) | j <- [max (y - 1) 0 .. min (y + 1) maxY], i <- [max (x - 1) 0 .. min (x + 1) maxX], (i, j) /= (x, y)]
            trees = length (filter (== '|') around)
            yards = length (filter (== '#') around)
         in case area ! (y, x) of
                '.' | trees >= 3 -> '|'
                '|' | yards >= 3 -> '#'
                '#' | not (yards >= 1 && trees >= 1) -> '.'
                acre -> acre

resourceValue :: Area -> Int
resourceValue area = length (filter (== '|') (elems area)) * length (filter (== '#') (elems area))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let rows = lines fileContent
        area = listArray ((0, 0), (length rows - 1, length (rows !! 0) - 1)) (concat rows) :: Area

        -- The area ends up repeating, so the far future is somewhere in the loop
        findLoop seen history current minute = case Map.lookup (elems current) seen of
            Just start -> (start, minute, reverse history)
            Nothing -> findLoop (Map.insert (elems current) minute seen) (current : history) (nextMinute current) (minute + 1)
        (loopStart, minute, history) = findLoop Map.empty [] area 0
        loopLength = minute - loopStart

        part1Res = resourceValue (history !! 10)
        part2Res = resourceValue (history !! (loopStart + (minutes - loopStart) `mod` loopLength))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
