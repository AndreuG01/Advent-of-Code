import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

move :: Char -> Maybe (Int, Int)
move 'N' = Just (0, 1)
move 'S' = Just (0, -1)
move 'E' = Just (1, 0)
move 'W' = Just (-1, 0)
move _ = Nothing

turnRight :: (Int, Int) -> Int -> (Int, Int)
turnRight point degrees = iterate (\(x, y) -> (y, -x)) point !! (degrees `div` 90)

degreesOf :: Char -> Int -> Int
degreesOf 'R' value = value
degreesOf _ value = 360 - value

-- Part 1: (dX, dY) is the direction the ship is facing
stepShip :: (Int, Int, Int, Int) -> (Char, Int) -> (Int, Int, Int, Int)
stepShip (x, y, dX, dY) (action, value) = case move action of
    Just (mX, mY) -> (x + mX * value, y + mY * value, dX, dY)
    Nothing
        | action == 'F' -> (x + dX * value, y + dY * value, dX, dY)
        | otherwise -> let (newX, newY) = turnRight (dX, dY) (degreesOf action value) in (x, y, newX, newY)

-- Part 2: the same, but N, S, E and W move the waypoint (wX, wY)
stepWaypoint :: (Int, Int, Int, Int) -> (Char, Int) -> (Int, Int, Int, Int)
stepWaypoint (x, y, wX, wY) (action, value) = case move action of
    Just (mX, mY) -> (x, y, wX + mX * value, wY + mY * value)
    Nothing
        | action == 'F' -> (x + wX * value, y + wY * value, wX, wY)
        | otherwise -> let (newX, newY) = turnRight (wX, wY) (degreesOf action value) in (x, y, newX, newY)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let instructions = [(action, read value) | (action : value) <- lines fileContent]
        (x1, y1, _, _) = foldl' stepShip (0, 0, 1, 0) instructions
        part1Res = abs x1 + abs y1
        (x2, y2, _, _) = foldl' stepWaypoint (0, 0, 10, 1) instructions
        part2Res = abs x2 + abs y2

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
