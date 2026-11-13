import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

generations :: Int
generations = 50000000000

nextGeneration :: Set.Set String -> Set.Set Int -> Set.Set Int
nextGeneration rules pots =
    Set.fromList
        [ pot
        | pot <- [Set.findMin pots - 2 .. Set.findMax pots + 2]
        , let pattern = [if Set.member (pot + i) pots then '#' else '.' | i <- [-2 .. 2]]
        , Set.member pattern rules
        ]

-- The plants without their position
shape :: Set.Set Int -> [Int]
shape pots = [pot - Set.findMin pots | pot <- Set.toAscList pots]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let (firstLine : _ : ruleLines) = lines fileContent
        initial = drop 2 (dropWhile (/= ':') firstLine)

        -- Only the rules that grow a plant matter
        rules = Set.fromList [take 5 line | line <- ruleLines, last line == '#']

        pots = Set.fromList [i | (i, pot) <- zip [0 ..] initial, pot == '#']

        run generation current
            -- Once the shape stops changing it only slides sideways every generation
            | generation > 20 && shape next == shape current =
                let shift = Set.findMin next - Set.findMin current
                 in (sum next, generation, shift, Set.size next)
            | otherwise = run (generation + 1) next
          where
            next = nextGeneration rules current

        (stableSum, generation, shift, count) = run 1 pots
        part1Res = sum (iterate (nextGeneration rules) pots !! 20)
        part2Res = stableSum + (generations - generation) * shift * count

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
