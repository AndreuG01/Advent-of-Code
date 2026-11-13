import Data.Bits (complement, shiftL, shiftR, (.&.), (.|.))
import Data.Char (isDigit)
import qualified Data.Map as Map
import System.Environment (getArgs)

mask :: Int
mask = 0xFFFF -- signals are 16-bit

-- Instructions are not in order, so each wire's signal is defined from the others.
-- Haskell is lazy: every wire is computed once, when it is first needed
signals :: Map.Map String [String] -> Map.Map String Int
signals circuit = values
  where
    values = Map.map evaluate circuit
    signal operand
        | all isDigit operand = read operand
        | otherwise = values Map.! operand
    -- e.g. "123 -> x" or "lx -> a"
    evaluate [operand] = signal operand
    evaluate ["NOT", operand] = complement (signal operand) .&. mask
    evaluate [one, action, two] = case action of
        "AND" -> signal one .&. signal two
        "OR" -> signal one .|. signal two
        "LSHIFT" -> (signal one `shiftL` signal two) .&. mask
        "RSHIFT" -> signal one `shiftR` signal two
        _ -> error ("Unknown action: " ++ action)
    evaluate operation = error ("Unknown operation: " ++ unwords operation)

parse :: String -> (String, [String])
parse line = (last parts, takeWhile (/= "->") parts)
  where
    parts = words line

main :: IO ()
main = do
    [path] <- getArgs
    circuit <- Map.fromList . map parse . filter (not . null) . lines <$> readFile path

    (part1Res, part2Res) <-
        if Map.member "a" circuit
            then do
                let part1 = signals circuit Map.! "a"
                    -- Part 2: override wire b with part 1's signal and rerun
                    part2 = signals (Map.insert "b" [show part1] circuit) Map.! "a"
                return (part1, part2)
            else do
                -- The example has no wire "a": show every wire instead
                mapM_ (\(wire, value) -> putStrLn (wire ++ ": " ++ show value)) (Map.toList (signals circuit))
                return (0, 0)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
