import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as M
import qualified Data.Sequence as Seq
import qualified Data.Set as S
import System.Environment (getArgs)

type Pos = (Int, Int)

-- Number of tiles of the shortest path, or 0 if there is no path
bfsPath :: [Pos] -> Int -> Int
bfsPath blockedPositions dims = go (Seq.singleton (0, 0)) (M.singleton (0, 0) 1)
  where
    blocked = S.fromList blockedPositions
    go queue tiles = case Seq.viewl queue of
        Seq.EmptyL -> 0
        pos@(x, y) Seq.:< rest
            | pos == (dims - 1, dims - 1) -> tiles M.! pos
            | otherwise ->
                let next =
                        [ (nx, ny)
                        | (dx, dy) <- [(-1, 0), (1, 0), (0, -1), (0, 1)]
                        , let (nx, ny) = (x + dx, y + dy)
                        , nx >= 0 && nx < dims && ny >= 0 && ny < dims
                        , not (S.member (nx, ny) blocked)
                        , not (M.member (nx, ny) tiles)
                        ]
                    steps = tiles M.! pos + 1
                 in go (foldl (Seq.|>) rest next) (foldr (\cell -> M.insert cell steps) tiles next)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let numBytes = 1024
        blockedPositions = [(read x, read y) | line <- fileContent, let (y, _ : x) = break (== ',') line] :: [Pos]
        dims = 71
        part1Res = bfsPath (take (numBytes + 1) blockedPositions) dims - 1

        -- Binary search for part 2, to do a "speeded up brute force approach"
        search left right firstFailure
            | left > right = firstFailure
            | bfsPath (take idx blockedPositions) dims > 0 = search (idx + 1) right firstFailure
            | otherwise = search left (idx - 1) idx
          where
            idx = left + (right - left) `div` 2
        firstFailure = search 0 (length blockedPositions - 1) (-1)

        -- Without any failure the index counts from the end, as a negative index does in Python
        lastIdx = if firstFailure - 1 < 0 then firstFailure - 1 + length blockedPositions else firstFailure - 1
        (firstX, firstY) = blockedPositions !! lastIdx

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show firstY ++ "," ++ show firstX)
