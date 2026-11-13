import Data.Array (Array, bounds, listArray, (!))
import Data.Char (isAlpha)
import qualified Data.Map.Strict as Map
import Data.Sequence (Seq, ViewL (..), viewl, (|>))
import qualified Data.Sequence as Seq
import System.Environment (getArgs)

data Operand = Register Char | Number Int

data Instruction = Instruction {name :: String, x :: Operand, y :: Operand}

data Program = Program
    { registers :: Map.Map Char Int
    , position :: !Int
    , queue :: Seq Int
    , sent :: !Int
    }

parseOperand :: String -> Operand
parseOperand operand@(first : _)
    | isAlpha first = Register first
    | otherwise = Number (read operand)
parseOperand [] = Number 0

parseInstruction :: String -> Instruction
parseInstruction line = case words line of
    [instruction, a, b] -> Instruction instruction (parseOperand a) (parseOperand b)
    [instruction, a] -> Instruction instruction (parseOperand a) (Number 0)
    _ -> error ("bad line " ++ line)

valueOf :: Map.Map Char Int -> Operand -> Int
valueOf values (Register register) = Map.findWithDefault 0 register values
valueOf _ (Number number) = number

-- mod in Haskell takes the sign of the divisor, as in Python
arithmetic :: Map.Map Char Int -> Instruction -> Map.Map Char Int
arithmetic values (Instruction instruction (Register target) operand) = case instruction of
    "set" -> Map.insert target value values
    "add" -> Map.insert target (current + value) values
    "mul" -> Map.insert target (current * value) values
    "mod" -> Map.insert target (current `mod` value) values
    _ -> values
  where
    value = valueOf values operand
    current = Map.findWithDefault 0 target values
arithmetic values _ = values

inProgram :: Array Int Instruction -> Int -> Bool
inProgram program at = at >= fst (bounds program) && at <= snd (bounds program)

recoverFrequency :: Array Int Instruction -> Int
recoverFrequency program = go Map.empty 0 0
  where
    go values at lastSound
        | not (inProgram program at) = lastSound
        | otherwise = case name instruction of
            "snd" -> go values (at + 1) (valueOf values (x instruction))
            "rcv"
                | valueOf values (x instruction) /= 0 -> lastSound
                | otherwise -> go values (at + 1) lastSound
            "jgz"
                | valueOf values (x instruction) > 0 -> go values (at + valueOf values (y instruction)) lastSound
                | otherwise -> go values (at + 1) lastSound
            _ -> go (arithmetic values instruction) (at + 1) lastSound
      where
        instruction = program ! at

-- Runs until the program waits or ends, and returns how many instructions ran
runUntilBlocked :: Array Int Instruction -> Program -> Program -> (Program, Program, Int)
runUntilBlocked program = go 0
  where
    go !executed me other
        | not (inProgram program (position me)) = (me, other, executed)
        | otherwise = case name instruction of
            "snd" ->
                go (executed + 1) (advance me){sent = sent me + 1} other{queue = queue other |> value (x instruction)}
            "rcv" -> case viewl (queue me) of
                EmptyL -> (me, other, executed) -- wait for the other program
                received :< rest ->
                    let Register target = x instruction
                     in go (executed + 1) (advance me){registers = Map.insert target received (registers me), queue = rest} other
            "jgz"
                | value (x instruction) > 0 ->
                    go (executed + 1) me{position = position me + value (y instruction)} other
                | otherwise -> go (executed + 1) (advance me) other
            _ -> go (executed + 1) (advance me){registers = arithmetic (registers me) instruction} other
      where
        instruction = program ! position me
        value = valueOf (registers me)
        advance current = current{position = position current + 1}

-- Take turns until neither program can move: that is the deadlock
deadlock :: Array Int Instruction -> Program -> Program -> Program
deadlock program program0 program1
    | executed0 + executed1 > 0 = deadlock program program0'' program1''
    | otherwise = program1''
  where
    (program0', program1', executed0) = runUntilBlocked program program0 program1
    (program1'', program0'', executed1) = runUntilBlocked program program1' program0'

newProgram :: Int -> Program
newProgram programId = Program (Map.singleton 'p' programId) 0 Seq.empty 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let instructions = map parseInstruction (lines fileContent)
        program = listArray (0, length instructions - 1) instructions
        part1Res = recoverFrequency program
        part2Res = sent (deadlock program (newProgram 0) (newProgram 1))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
