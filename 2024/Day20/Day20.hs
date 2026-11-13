import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as S
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Char

-- How many cheats of at most maxCheat moves save at least 100 picoseconds
cheatSavings :: UArray (Int, Int) Int -> [(Int, Int)] -> Int -> Int
cheatSavings distanceTo track maxCheat =
    -- A cheat goes in a straight line through walls from one track tile to
    -- another one at most maxCheat moves away (Manhattan distance). It saves
    -- the part of the track it skips minus the moves the cheat itself takes.
    length
        [ ()
        | (x, y) <- track
        , dx <- [-maxCheat .. maxCheat]
        , let rest = maxCheat - abs dx
        , dy <- [-rest .. rest]
        , let target = (x + dx, y + dy)
        , inRange (bounds distanceTo) target
        , distanceTo ! target >= 0
        , distanceTo ! target - distanceTo ! (x, y) - abs dx - abs dy >= 100
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid
        start : _ = [pos | (pos, 'S') <- assocs grid]
        end : _ = [pos | (pos, 'E') <- assocs grid]

        -- There is a single path from S to E, so walk it and store how many
        -- picoseconds it takes to reach every tile of the track
        walk pos@(x, y) visited
            | pos == end = [pos]
            | otherwise = case [next | (dx, dy) <- [(1, 0), (-1, 0), (0, 1), (0, -1)], let next = (x + dx, y + dy), grid ! next /= '#', not (S.member next visited)] of
                next : _ -> pos : walk next (S.insert next visited)
                [] -> [pos]
        track = walk start (S.singleton start)
        distanceTo = accumArray (\_ value -> value) (-1) (bounds grid) (zip track [0 ..]) :: UArray (Int, Int) Int

    putStrLn ("Part 1 res: " ++ show (cheatSavings distanceTo track 2))
    -- Part 2: cheats can now last up to 20 picoseconds
    putStrLn ("Part 2 res: " ++ show (cheatSavings distanceTo track 20))
