import Data.Bits (popCount)
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isInfixOf)
import qualified Data.Map.Strict as Map
import Data.Sequence (Seq, ViewL (..), viewl, (|>))
import qualified Data.Sequence as Seq
import System.Environment (getArgs)

type Point = (Int, Int)

isOpen :: Int -> Point -> Bool
isOpen favourite (x, y) = even (popCount (x * x + 3 * x + 2 * x * y + y + y * y + favourite))

search :: Int -> Point -> Seq Point -> Map.Map Point Int -> Int -> (Map.Map Point Int, Int)
search favourite target queue steps part1 = case viewl queue of
    EmptyL -> (steps, part1)
    current@(x, y) :< rest
        -- Stop once the target is found and every place within 50 steps is seen
        | newPart1 /= 0 && distance > 50 -> (steps, newPart1)
        | otherwise -> search favourite target (foldl' (|>) rest new) newSteps newPart1
      where
        distance = steps Map.! current
        newPart1 = if current == target then distance else part1
        new = [next | next@(nextX, nextY) <- [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)], nextX >= 0, nextY >= 0, Map.notMember next steps, isOpen favourite next]
        newSteps = foldl' (\known next -> Map.insert next (distance + 1) known) steps new

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let favourite = read fileContent
        -- The example walks to another place
        target = if "example" `isInfixOf` path then (7, 4) else (31, 39)
        (steps, part1Res) = search favourite target (Seq.singleton (1, 1)) (Map.singleton (1, 1) 0) 0
        part2Res = Map.size (Map.filter (<= 50) steps)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
