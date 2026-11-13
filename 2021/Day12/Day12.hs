import Data.Char (isUpper)
import qualified Data.Map as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

type Graph = Map.Map String [String]

countPaths :: Graph -> String -> Set.Set String -> Bool -> Int
countPaths graph node visitedSmall canRepeat
    -- Depth first search. visitedSmall has the small caves of the current path.
    | node == "end" = 1
    | otherwise = sum (map paths (graph Map.! node))
  where
    paths child
        | child == "start" = 0
        | all isUpper child = countPaths graph child visitedSmall canRepeat
        | not (Set.member child visitedSmall) = countPaths graph child (Set.insert child visitedSmall) canRepeat
        -- Second visit to this small cave: it stays in visitedSmall and no more repeats are allowed
        | canRepeat = countPaths graph child visitedSmall False
        | otherwise = 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let edges = [(first, second) | line <- fileContent, let (first, _ : second) = break (== '-') line]
        graph = Map.fromListWith (flip (++)) (concat [[(first, [second]), (second, [first])] | (first, second) <- edges])
        part1Res = countPaths graph "start" Set.empty False
        part2Res = countPaths graph "start" Set.empty True

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
