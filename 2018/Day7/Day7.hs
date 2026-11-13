import Data.Char (isSpace, ord)
import Data.List (dropWhileEnd, isInfixOf)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let pairs = [(words line !! 1 !! 0, words line !! 7 !! 0) | line <- lines fileContent]
        -- requirements[step] = the steps that must finish before it
        requirements = Map.fromListWith Set.union [(after, Set.singleton before) | (before, after) <- pairs]
        steps = Set.fromList (concat [[before, after] | (before, after) <- pairs])

        available done started =
            [ s
            | s <- Set.toAscList steps
            , not (Set.member s started)
            , Map.findWithDefault Set.empty s requirements `Set.isSubsetOf` done
            ]

        buildOrder order
            | length order == Set.size steps = order
            | otherwise = let done = Set.fromList order in buildOrder (order ++ [available done done !! 0])
        part1Res = buildOrder []

        -- The example has fewer workers and shorter steps than the real input
        (workers, baseTime) = if "example" `isInfixOf` path then (2, 0) else (5, 60)

        -- running: step -> second it ends
        work done started running second
            | Set.size done == Set.size steps = second
            | otherwise =
                let start (running', started') step
                        | Map.size running' < workers = (Map.insert step (second + baseTime + ord step - ord 'A' + 1) running', Set.insert step started')
                        | otherwise = (running', started')
                    (running2, started2) = foldl start (running, started) (available done started)
                    -- Jump to the moment the next step ends
                    second2 = minimum (Map.elems running2)
                    (finished, stillRunning) = Map.partition (== second2) running2
                 in work (Set.union done (Map.keysSet finished)) started2 stillRunning second2
        part2Res = work Set.empty Set.empty Map.empty 0

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show (part2Res :: Int))
