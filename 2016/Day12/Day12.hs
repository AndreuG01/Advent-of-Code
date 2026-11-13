import Data.Array (Array, bounds, inRange, listArray, (!))
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

run :: Array Int [String] -> Int -> Int
run program c = go 0 (Map.fromList [("a", 0), ("b", 0), ("c", c), ("d", 0)])
  where
    instructionAt i = if inRange (bounds program) i then Just (program ! i) else Nothing
    go i registers = case instructionAt i of
        Nothing -> registers Map.! "a"
        Just instruction
            | isAddLoop instructionAt i ->
                let target = instruction !! 1
                    counter = program ! (i + 1) !! 1
                 in go (i + 3) (Map.insert counter 0 (Map.insert target (registers Map.! target + registers Map.! counter) registers))
            | otherwise -> case instruction of
                ["cpy", x, y] -> go (i + 1) (Map.insert y (value registers x) registers)
                ["inc", x] -> go (i + 1) (Map.adjust (+ 1) x registers)
                ["dec", x] -> go (i + 1) (Map.adjust (subtract 1) x registers)
                ["jnz", x, y] | value registers x /= 0 -> go (i + value registers y) registers
                _ -> go (i + 1) registers

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let instructions = map words (lines fileContent)
        program = listArray (0, length instructions - 1) instructions
        part1Res = run program 0
        part2Res = run program 1

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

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
