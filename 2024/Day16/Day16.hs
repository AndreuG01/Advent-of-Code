import Data.Array.ST (newArray, readArray, runSTUArray, writeArray)
import Data.Array.Unboxed
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as S
import System.Environment (getArgs)

type Grid = UArray (Int, Int) Char

inf :: Int
inf = maxBound

direction :: Int -> (Int, Int)
direction dirIdx = [(0, 1), (1, 0), (0, -1), (-1, 0)] !! dirIdx

-- Cheapest cost of every (tile, facing) state from the sources. When searching
-- backwards from E, moves go against the facing direction. The set ordered by
-- score works as the priority queue.
stateCosts :: Grid -> [(Int, Int, Int)] -> Bool -> UArray Int Int
stateCosts grid sources backwards = runSTUArray $ do
    costs <- newArray (0, stateId (rows - 1) (cols - 1) 3) inf
    let loop queue = case S.minView queue of
            Nothing -> return costs
            Just ((score, x, y, dirIdx), rest) -> do
                known <- readArray costs (stateId x y dirIdx)
                if known /= inf
                    then loop rest
                    else do
                        writeArray costs (stateId x y dirIdx) score
                        -- Moving one step, or turning 90 degrees on the spot
                        let step = if backwards then -1 else 1
                            (dx, dy) = direction dirIdx
                            (nx, ny) = (x + step * dx, y + step * dy)
                            moves =
                                [(score + 1, nx, ny, dirIdx) | grid ! (nx, ny) /= '#']
                                    ++ [(score + 1000, x, y, (dirIdx + 1) `mod` 4), (score + 1000, x, y, (dirIdx + 3) `mod` 4)]
                        loop (foldr S.insert rest moves)
    loop (S.fromList [(0, x, y, dirIdx) | (x, y, dirIdx) <- sources])
  where
    (_, (maxX, maxY)) = bounds grid
    rows = maxX + 1
    cols = maxY + 1
    stateId x y dirIdx = (x * cols + y) * 4 + dirIdx

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let rows = length fileContent
        cols = maximum (map length fileContent)
        grid = listArray ((0, 0), (rows - 1, cols - 1)) (concat fileContent) :: Grid
        stateId x y dirIdx = (x * cols + y) * 4 + dirIdx
        (startX, startY) : _ = [pos | (pos, 'S') <- assocs grid]
        (endX, endY) : _ = [pos | (pos, 'E') <- assocs grid]

        fromStart = stateCosts grid [(startX, startY, 0)] False
        fromEnd = stateCosts grid [(endX, endY, dirIdx) | dirIdx <- [0 .. 3]] True

        bestScore = minimum [fromStart ! stateId endX endY dirIdx | dirIdx <- [0 .. 3]]
        -- A state is on a best path when the cheapest way from S to it plus the
        -- cheapest way from it to E adds up to the best score
        onBestPath (x, y) = or [a /= inf && b /= inf && a + b == bestScore | dirIdx <- [0 .. 3], let a = fromStart ! stateId x y dirIdx, let b = fromEnd ! stateId x y dirIdx]
        part2Res = length (filter onBestPath (indices grid))

    putStrLn ("Part 1 res: " ++ show bestScore)
    putStrLn ("Part 2 res: " ++ show part2Res)
