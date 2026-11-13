import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Monkeys = Map.Map String [String]

evaluate :: Monkeys -> String -> Int
evaluate monkeys name = case monkeys Map.! name of
    [number] -> read number
    [left, op, right] -> apply op (evaluate monkeys left) (evaluate monkeys right)
    _ -> 0
  where
    apply "+" = (+)
    apply "-" = (-)
    apply "*" = (*)
    apply _ = div

dependsOnHuman :: Monkeys -> String -> Bool
dependsOnHuman _ "humn" = True
dependsOnHuman monkeys name = case monkeys Map.! name of
    [left, _, right] -> dependsOnHuman monkeys left || dependsOnHuman monkeys right
    _ -> False

-- Goes down the side with humn, undoing each operation so that name gives target
solveHuman :: Monkeys -> String -> Int -> Int
solveHuman _ "humn" target = target
solveHuman monkeys name target
    | dependsOnHuman monkeys leftName =
        let right = evaluate monkeys rightName
         in solveHuman monkeys leftName $ case op of
                "+" -> target - right
                "-" -> target + right
                "*" -> target `div` right
                _ -> target * right
    | otherwise =
        let left = evaluate monkeys leftName
         in solveHuman monkeys rightName $ case op of
                "+" -> target - left
                "-" -> left - target
                "*" -> target `div` left
                _ -> left `div` target
  where
    [leftName, op, rightName] = monkeys Map.! name

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let monkeys = Map.fromList [(takeWhile (/= ':') line, words (drop 2 (dropWhile (/= ':') line))) | line <- fileContent]
        part1Res = evaluate monkeys "root"
        [rootLeft, _, rootRight] = monkeys Map.! "root"
        part2Res =
            if dependsOnHuman monkeys rootLeft
                then solveHuman monkeys rootLeft (evaluate monkeys rootRight)
                else solveHuman monkeys rootRight (evaluate monkeys rootLeft)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
