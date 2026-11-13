import Data.List (foldl')
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

check :: String -> Int -> Int -> Bool
check ">" = (>)
check "<" = (<)
check ">=" = (>=)
check "<=" = (<=)
check "==" = (==)
check _ = (/=)

-- e.g. "c inc -20 if c == 10"
runLine :: (Map.Map String Int, Int) -> String -> (Map.Map String Int, Int)
runLine (registers, highest) line
    | check comparison (created Map.! other) (read value) = (Map.insert register changed created, max highest changed)
    | otherwise = (created, highest)
  where
    [register, action, amount, _, other, comparison, value] = words line
    created = Map.insertWith (+) other 0 registers -- reading a register creates it
    change = if action == "inc" then read amount else negate (read amount)
    changed = Map.findWithDefault 0 register created + change

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let (registers, part2Res) = foldl' runLine (Map.empty, 0) (lines fileContent)
        part1Res = maximum (Map.elems registers)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
