import Data.List (isSuffixOf)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Positions = Map.Map String (String, String)

stepsToZ :: String -> Positions -> String -> Int
stepsToZ instructions positions node = length (takeWhile (not . ("Z" `isSuffixOf`)) (scanl move node (cycle instructions)))
  where
    move searchPos dir = let (left, right) = positions Map.! searchPos in if dir == 'L' then left else right

solve :: [String] -> String -> Positions -> Int
solve startNodes instructions positions = foldl lcm 1 (map (stepsToZ instructions positions) startNodes)

main :: IO ()
main = do
    [path] <- getArgs
    (instructions : _ : nodeLines) <- lines <$> readFile path

    let positions = Map.fromList [(take 3 line, (take 3 (drop 7 line), take 3 (drop 12 line))) | line <- nodeLines]
        part2Start = filter ("A" `isSuffixOf`) (Map.keys positions)

        -- The second example has no AAA node, so part 1 only runs when it exists
        part1Res = if Map.member "AAA" positions then solve ["AAA"] instructions positions else 0
        part2Res = solve part2Start instructions positions

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
