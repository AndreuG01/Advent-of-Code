import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, foldl')
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every number in the text, with its sign
numbers :: String -> [Int]
numbers [] = []
numbers ('-' : rest@(c : _)) | isDigit c = let (digits, after) = span isDigit rest in negate (read digits) : numbers after
numbers text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : numbers after
    | otherwise = numbers rest

-- Distance from a value to the range [low, low + size - 1]
axisDistance :: Int -> Int -> Int -> Int
axisDistance value low size
    | value < low = low - value
    | value > low + size - 1 = value - (low + size - 1)
    | otherwise = 0

-- Bots that reach at least one point of the cube
botsInRange :: [[Int]] -> Int -> Int -> Int -> Int -> Int
botsInRange bots x y z size =
    length [() | [bx, by, bz, r] <- bots, axisDistance bx x size + axisDistance by y size + axisDistance bz z size <= r]

originDistance :: Int -> Int -> Int -> Int -> Int
originDistance x y z size = axisDistance 0 x size + axisDistance 0 y size + axisDistance 0 z size

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "pos=<0,0,0>, r=4" -> [0, 0, 0, 4]
    let bots = map numbers (lines fileContent)

        strongest = foldl1 (\best bot -> if bot !! 3 > best !! 3 then bot else best) bots
        [sx, sy, sz, sr] = strongest
        part1Res = length [() | [x, y, z, _] <- bots, abs (x - sx) + abs (y - sy) + abs (z - sz) <= sr]

        -- A cube big enough for everything, split in 8 again and again. The queue
        -- always takes the cube that could hold the most bots, so the first single
        -- point to come out is the best one
        largest = maximum (map abs (concat bots))
        size0 = until (> largest) (* 2) 1
        corner = -size0
        cube x y z size = (-(botsInRange bots x y z size), originDistance x y z size, size, x, y, z)

        search queue =
            let ((_, distance, size, x, y, z), rest) = Set.deleteFindMin queue
                half = size `div` 2
             in if size == 1
                    then distance
                    else search (foldl' (flip Set.insert) rest [cube (x + dx) (y + dy) (z + dz) half | dx <- [0, half], dy <- [0, half], dz <- [0, half]])
        part2Res = search (Set.singleton (cube corner corner corner (2 * size0)))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
