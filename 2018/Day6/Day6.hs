import Data.Char (isSpace)
import Data.List (dropWhileEnd, elemIndex, foldl', isInfixOf)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import Data.Maybe (fromJust)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

readCoordinate :: String -> (Int, Int)
readCoordinate line = let (x, rest) = break (== ',') line in (read x, read (drop 2 rest))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let coordinates = map readCoordinate (lines fileContent)

        -- The example uses a smaller limit than the real input
        maxTotal = if "example" `isInfixOf` path then 32 else 10000

        minX = minimum (map fst coordinates)
        maxX = maximum (map fst coordinates)
        minY = minimum (map snd coordinates)
        maxY = maximum (map snd coordinates)

        cells =
            [ (x, y, distances)
            | x <- [minX .. maxX]
            , y <- [minY .. maxY]
            , let distances = [abs (x - cx) + abs (y - cy) | (cx, cy) <- coordinates]
            ]

        part2Res = length [() | (_, _, distances) <- cells, sum distances < maxTotal]

        -- (owner, whether the cell is on the border) for the cells with a single closest coordinate
        owned =
            [ (owner, x `elem` [minX, maxX] || y `elem` [minY, maxY])
            | (x, y, distances) <- cells
            , let closest = minimum distances
            , length (filter (== closest) distances) == 1
            , let owner = fromJust (elemIndex closest distances)
            ]
        areas = IntMap.fromListWith (+) [(owner, 1 :: Int) | (owner, _) <- owned]
        -- An area that reaches the border keeps growing outside of it
        infinite = IntSet.fromList [owner | (owner, True) <- owned]
        part1Res = maximum (0 : [area | (owner, area) <- IntMap.toList areas, not (IntSet.member owner infinite)])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
