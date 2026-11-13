import Data.Array (Array, bounds, inRange, listArray, (!))
import Data.List (isInfixOf)
import System.Environment (getArgs)

data Instruction = Instruction String Char Int

parse :: String -> Instruction
parse line = case words (filter (/= ',') line) of
    ["jmp", offset] -> Instruction "jmp" 'a' (readOffset offset)
    [action, [reg]] -> Instruction action reg 0
    [action, [reg], offset] -> Instruction action reg (readOffset offset)
    _ -> error ("Invalid line: " ++ line)
  where
    readOffset ('+' : num) = read num
    readOffset num = read num

-- Registers are (a, b)
run :: Array Int Instruction -> (Int, Int) -> (Int, Int)
run instructions = go 0
  where
    go pc registers
        | not (inRange (bounds instructions) pc) = registers
        | otherwise = case instructions ! pc of
            Instruction "hlf" reg _ -> go (pc + 1) (update reg (`div` 2))
            Instruction "tpl" reg _ -> go (pc + 1) (update reg (* 3))
            Instruction "inc" reg _ -> go (pc + 1) (update reg (+ 1))
            Instruction "jmp" _ offset -> go (pc + offset) registers
            Instruction "jie" reg offset | even (get reg) -> go (pc + offset) registers
            Instruction "jio" reg offset | get reg == 1 -> go (pc + offset) registers -- jump if ONE, not if odd
            _ -> go (pc + 1) registers
      where
        get 'a' = fst registers
        get _ = snd registers
        update 'a' f = (f (fst registers), snd registers)
        update _ f = (fst registers, f (snd registers))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    let instructions = listArray (0, length fileContent - 1) fileContent
        (a, b) = run instructions (0, 0)
        -- The puzzle's example asks for register a
        part1Res = if "example" `isInfixOf` path then a else b
        -- Part 2: same program, but register a starts at 1
        part2Res = snd (run instructions (1, 0))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
