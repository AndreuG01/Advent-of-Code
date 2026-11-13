import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

type Program = [(String, Int)]

parseLine :: String -> (String, Int)
parseLine line = (operation, value argument)
  where
    [operation, argument] = words line
    value ('+' : digits) = read digits
    value digits = read digits

-- Returns the accumulator and whether the program reached its end
run :: Program -> (Int, Bool)
run program = go 0 0 Set.empty
  where
    size = length program
    go acc pos visited
        | pos >= size || Set.member pos visited = (acc, pos >= size)
        | otherwise = case program !! pos of
            ("acc", argument) -> go (acc + argument) (pos + 1) (Set.insert pos visited)
            ("jmp", argument) -> go acc (pos + argument) (Set.insert pos visited)
            _ -> go acc (pos + 1) (Set.insert pos visited)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let program = map parseLine (lines fileContent)
        part1Res = fst (run program)

        -- Part 2: try swapping each jmp and nop until the program ends
        swap "jmp" = "nop"
        swap _ = "jmp"
        fixes = [before ++ (swap operation, argument) : after | i <- [0 .. length program - 1], let (before, (operation, argument) : after) = splitAt i program, operation /= "acc"]
        part2Res = head ([acc | fixed <- fixes, let (acc, finished) = run fixed, finished] ++ [0])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
