import Data.Array.Unboxed
import Data.List (foldl')
import System.Environment (getArgs)

type Image = UArray (Int, Int) Bool

enhance :: UArray Int Bool -> (Image, Bool) -> (Image, Bool)
enhance algorithm (image, outside) = (enhanced, newOutside)
  where
    (_, (lastRow, lastColumn)) = bounds image
    pixel point = if inRange (bounds image) point then image ! point else outside
    index i j = foldl' (\value point -> value * 2 + fromEnum (pixel point)) 0 [(row, column) | row <- [i - 2 .. i], column <- [j - 2 .. j]]
    enhanced = listArray ((0, 0), (lastRow + 2, lastColumn + 2)) [algorithm ! index i j | i <- [0 .. lastRow + 2], j <- [0 .. lastColumn + 2]]
    -- The infinite outside is all the same pixel, but it can change on every step
    newOutside = algorithm ! (if outside then 511 else 0)

countLit :: Image -> Int
countLit image = length (filter id (elems image))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    -- The algorithm can be split over several lines, up to the first empty line
    let (algorithmLines, _ : imageLines) = break null fileContent
        algorithmText = concat algorithmLines
        algorithm = listArray (0, length algorithmText - 1) (map (== '#') algorithmText)
        image = listArray ((0, 0), (length imageLines - 1, length (head imageLines) - 1)) (map (== '#') (concat imageLines))
        steps = iterate (enhance algorithm) (image, False)

        part1Res = countLit (fst (steps !! 2))
        part2Res = countLit (fst (steps !! 50))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
