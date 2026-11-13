import Data.Array
import Data.List (mapAccumL, sort)
import qualified Data.Set as Set
import System.Environment (getArgs)

type Point = (Int, Int)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let numRows = length fileContent
        numColumns = length (head fileContent)
        allPoints = listArray ((0, 0), (numRows - 1, numColumns - 1)) [read [char] | char <- concat fileContent] :: Array Point Int

        neighbors (row, column) =
            filter (inRange (bounds allPoints)) [(row, column - 1), (row, column + 1), (row - 1, column), (row + 1, column)]

        sizeBassin visited point
            | allPoints ! point == 9 || Set.member point visited = (visited, 0)
            | otherwise = foldl visit (Set.insert point visited, 1) (neighbors point)
          where
            visit (seen, size) next = let (seen', nextSize) = sizeBassin seen next in (seen', size + nextSize)

        lowPoints = [point | point <- indices allPoints, all ((allPoints ! point <) . (allPoints !)) (neighbors point)]

        part1Res = sum [allPoints ! point + 1 | point <- lowPoints]
        (_, bassinSizes) = mapAccumL sizeBassin Set.empty lowPoints
        part2Res = product (take 3 (reverse (sort bassinSizes)))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
