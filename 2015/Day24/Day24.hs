import Data.List (sortOn, (\\))
import System.Environment (getArgs)

combinations :: Int -> [Int] -> [[Int]]
combinations 0 _ = [[]]
combinations _ [] = []
combinations size (x : rest) = map (x :) (combinations (size - 1) rest) ++ combinations size rest

-- Every group of the smallest size that adds up to target comes first
groupsOf :: Int -> [Int] -> [[[Int]]]
groupsOf target weights = [[group | group <- combinations size weights, sum group == target] | size <- [1 .. length weights]]

canSplit :: [Int] -> Int -> Int -> Bool
canSplit weights 1 target = sum weights == target
canSplit weights numGroups target = or [canSplit (weights \\ group) (numGroups - 1) target | groups <- groupsOf target weights, group <- groups]

bestEntanglement :: [Int] -> Int -> Int
bestEntanglement weights numGroups = case valid of
    (entanglement : _) -> entanglement
    [] -> 0
  where
    target = sum weights `div` numGroups
    -- Sizes go up, so the first size with a valid group has the fewest packages.
    -- The rest of the packages also have to split into equal groups
    valid =
        [ product group
        | groups <- groupsOf target weights
        , group <- sortOn product groups
        , canSplit (weights \\ group) (numGroups - 1) target
        ]

main :: IO ()
main = do
    [path] <- getArgs
    weights <- map read . words <$> readFile path

    putStrLn ("Part 1 res: " ++ show (bestEntanglement weights 3))
    putStrLn ("Part 2 res: " ++ show (bestEntanglement weights 4))
