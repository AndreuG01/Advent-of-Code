import Data.List (foldl')
import qualified Data.Set as Set
import System.Environment (getArgs)

type Position = (Int, Int)

-- Moves tail one step towards head, if they are no longer touching
follow :: Position -> Position -> Position
follow (hx, hy) (tx, ty)
    | abs dx > 1 || abs dy > 1 = (tx + signum dx, ty + signum dy)
    | otherwise = (tx, ty)
  where
    dx = hx - tx
    dy = hy - ty

moveHead :: String -> Position -> Position
moveHead "U" (x, y) = (x, y + 1)
moveHead "D" (x, y) = (x, y - 1)
moveHead "R" (x, y) = (x + 1, y)
moveHead _ (x, y) = (x - 1, y)

simulate :: [String] -> Int -> Int
simulate directions numKnots = Set.size (snd (foldl' step (replicate numKnots (0, 0), Set.singleton (0, 0)) directions))
  where
    step (knots, tailPos) direction =
        let newHead = moveHead direction (head knots)
            newKnots = scanl follow newHead (tail knots)
         in (newKnots, Set.insert (last newKnots) tailPos)

main :: IO ()
main = do
    [path] <- getArgs
    moves <- map words . filter (not . null) . lines <$> readFile path

    -- One direction for every single step
    let directions = concat [replicate (read steps) direction | [direction, steps] <- moves]
        part1Res = simulate directions 2
        part2Res = simulate directions 10

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
