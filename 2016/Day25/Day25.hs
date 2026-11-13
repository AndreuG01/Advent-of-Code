import Data.Array (Array, bounds, inRange, listArray, (!))
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

isClock :: Array Int [String] -> Int -> Bool
isClock program a = go 0 0 Set.empty (Map.fromList [("a", a), ("b", 0), ("c", 0), ("d", 0)])
  where
    instructionAt i = if inRange (bounds program) i then Just (program ! i) else Nothing
    -- seen keeps the program states right after each output
    go i expected seen registers = case instructionAt i of
        Nothing -> False
        Just instruction
            | isAddLoop instructionAt i ->
                let target = instruction !! 1
                    counter = program ! (i + 1) !! 1
                 in go (i + 3) expected seen (Map.insert counter 0 (Map.insert target (registers Map.! target + registers Map.! counter) registers))
            | otherwise -> case instruction of
                ["cpy", x, y] -> go (i + 1) expected seen (Map.insert y (value registers x) registers)
                ["inc", x] -> go (i + 1) expected seen (Map.adjust (+ 1) x registers)
                ["dec", x] -> go (i + 1) expected seen (Map.adjust (subtract 1) x registers)
                ["jnz", x, y] | value registers x /= 0 -> go (i + value registers y) expected seen registers
                ["out", x]
                    | value registers x /= expected -> False
                    -- Back in a state already seen: the signal repeats forever
                    | state `Set.member` seen -> True
                    | otherwise -> go (i + 1) (1 - expected) (Set.insert state seen) registers
                  where
                    state = i : (1 - expected) : Map.elems registers
                _ -> go (i + 1) expected seen registers

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let instructions = map words (lines fileContent)
        program = listArray (0, length instructions - 1) instructions
        part1Res = head [a | a <- [1 ..], isClock program a]
        part2Res = "Merry Christmas!"

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

type Registers = Map.Map String Int

value :: Registers -> String -> Int
value registers operand = Map.findWithDefault (read operand) operand registers

-- "inc x, dec y, jnz y -2" adds y to x one by one
isAddLoop :: (Int -> Maybe [String]) -> Int -> Bool
isAddLoop instructionAt i = case (instructionAt i, instructionAt (i + 1), instructionAt (i + 2)) of
    (Just ("inc" : _), Just ["dec", counter], Just ["jnz", jumpCounter, "-2"]) -> jumpCounter == counter
    _ -> False
