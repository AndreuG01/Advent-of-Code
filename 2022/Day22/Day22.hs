import Data.Array
import Data.Char (isDigit)
import Data.List (elemIndex, foldl')
import Data.Maybe (fromMaybe)
import System.Environment (getArgs)

type Vec = (Int, Int, Int)

-- A face of the cube, with its place in the map and how it sits in 3D:
-- right and down are the map directions, and normal points out of the cube
data Face = Face {row, column :: Int, right, down, normal :: Vec}

di, dj :: [Int]
di = [0, 1, 0, -1]
dj = [1, 0, -1, 0]

turned :: Int -> Char -> Int
turned facing 'R' = (facing + 1) `mod` 4
turned facing 'L' = (facing + 3) `mod` 4
turned facing _ = facing

password :: (Int, Int, Int) -> Int
password (i, j, facing) = 1000 * (i + 1) + 4 * (j + 1) + facing

-- How much to walk, and where to turn afterwards
parseSteps :: String -> [(Int, Char)]
parseSteps [] = []
parseSteps text =
    let (digits, rest) = span isDigit text
     in case rest of
            (turn : rest') | turn `elem` "RL" -> (read digits, turn) : parseSteps rest'
            _ -> (read digits, ' ') : parseSteps (dropWhile (not . isDigit) rest)

negateV :: Vec -> Vec
negateV (a, b, c) = (-a, -b, -c)

add :: Vec -> Vec -> Vec
add (a, b, c) (x, y, z) = (a + x, b + y, c + z)

scale :: Vec -> Int -> Vec
scale (a, b, c) k = (a * k, b * k, c * k)

dot :: Vec -> Vec -> Int
dot (a, b, c) (x, y, z) = a * x + b * y + c * z

headings :: Face -> [Vec]
headings face = [right face, down face, negateV (right face), negateV (down face)]

main :: IO ()
main = do
    [path] <- getArgs
    text <- readFile path

    let allLines = lines text
        (boardText, rest) = break null allLines
        path' = concat (filter (not . null) rest)
        height = length boardText
        width = maximum (map length boardText)
        board = listArray ((0, 0), (height - 1, width - 1)) (concat [r ++ replicate (width - length r) ' ' | r <- boardText])
        steps = parseSteps path'

        tile i j
            | i < 0 || i >= height || j < 0 || j >= width = ' '
            | otherwise = board ! (i, j)
        start = (0, fromMaybe 0 (elemIndex '.' (head boardText)), 0)

        -- Walks number steps, stopping at a wall
        walk move number position@(i, j, facing)
            | number == 0 = position
            | tile nextI nextJ == '#' = position
            | otherwise = walk move (number - 1) (nextI, nextJ, nextFacing)
          where
            (nextI, nextJ, nextFacing) = move i j facing

        followSteps move = password (foldl' (\(i, j, facing) (number, turn) -> let (i', j', f') = walk move number (i, j, facing) in (i', j', turned f' turn)) start steps)

        flatMove i j facing = go i j
          where
            -- Keep going around the map until coming back to a tile
            go a b =
                let a' = (a + di !! facing) `mod` height
                    b' = (b + dj !! facing) `mod` width
                 in if tile a' b' /= ' ' then (a', b', facing) else go a' b'

        part1Res = followSteps flatMove

        tiles = length (filter (/= ' ') (elems board))
        size = last (takeWhile (\s -> s * s <= tiles `div` 6) [1 ..])

        -- Folds the map: walking over an edge of a face turns right, down and normal around that edge
        firstColumn = length (takeWhile (== ' ') (head boardText)) `div` size
        fold faces k
            | k >= length faces = faces
            | otherwise = fold (foldl' tryDirection faces [0 .. 3]) (k + 1)
          where
            face = faces !! k
            tryDirection fs direction
                | tile (r * size) (c * size) == ' ' || any (\f -> row f == r && column f == c) fs = fs
                | otherwise = fs ++ [next]
              where
                r = row face + di !! direction
                c = column face + dj !! direction
                next = case direction of
                    0 -> face {row = r, column = c, normal = right face, right = negateV (normal face)}
                    1 -> face {row = r, column = c, normal = down face, down = negateV (normal face)}
                    2 -> face {row = r, column = c, normal = negateV (right face), right = normal face}
                    _ -> face {row = r, column = c, normal = negateV (down face), down = normal face}
        faces = fold [Face 0 firstColumn (1, 0, 0) (0, 1, 0) (0, 0, 1)] 0

        cubeMove i j facing
            | sameFace = (nextI, nextJ, facing)
            | otherwise = (row other * size + (dot arrival (down other) + size - 1) `div` 2, column other * size + (dot arrival (right other) + size - 1) `div` 2, newFacing)
          where
            nextI = i + di !! facing
            nextJ = j + dj !! facing
            sameFace = nextI >= 0 && nextJ >= 0 && nextI `div` size == i `div` size && nextJ `div` size == j `div` size
            face = head [f | f <- faces, row f == i `div` size, column f == j `div` size]
            heading = headings face !! facing
            -- Over the edge, the new face looks where we were heading and we now go against the old normal
            other = head [f | f <- faces, normal f == heading]
            newHeading = negateV (normal face)

            -- Tiles use doubled coordinates from the centre of the face, so that they are always integers
            position = add (scale (right face) (2 * (j `mod` size) + 1 - size)) (scale (down face) (2 * (i `mod` size) + 1 - size))
            alongEdge = add position (scale heading (-(dot position heading)))
            arrival = add alongEdge (scale newHeading (1 - size))
            newFacing = fromMaybe 0 (elemIndex newHeading (headings other))

        part2Res = followSteps cubeMove

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
