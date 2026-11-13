import Data.Array (Array, bounds, listArray, (!))
import Data.Char (isAlpha)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

data Operand = Register Char | Number Int

data Instruction = Instruction String Operand Operand

parseOperand :: String -> Operand
parseOperand operand@(first : _)
    | isAlpha first = Register first
    | otherwise = Number (read operand)
parseOperand [] = Number 0

parseInstruction :: String -> Instruction
parseInstruction line = Instruction name (parseOperand x) (parseOperand y)
  where
    [name, x, y] = words line

valueOf :: Map.Map Char Int -> Operand -> Int
valueOf registers (Register register) = Map.findWithDefault 0 register registers
valueOf _ (Number number) = number

-- Returns the registers and how many times mul ran
run :: Array Int Instruction -> Int -> Int -> (Map.Map Char Int, Int)
run program a stop = go (Map.singleton 'a' a) 0 0
  where
    go registers position !mulCount
        | position < 0 || position > snd (bounds program) || position == stop = (registers, mulCount)
        | otherwise = case program ! position of
            Instruction "set" (Register x) y -> go (Map.insert x (valueOf registers y) registers) (position + 1) mulCount
            Instruction "sub" (Register x) y -> go (Map.insert x (current x - valueOf registers y) registers) (position + 1) mulCount
            Instruction "mul" (Register x) y -> go (Map.insert x (current x * valueOf registers y) registers) (position + 1) (mulCount + 1)
            Instruction "jnz" x y
                | valueOf registers x /= 0 -> go registers (position + valueOf registers y) mulCount
            _ -> go registers (position + 1) mulCount
      where
        current register = Map.findWithDefault 0 register registers

isPrime :: Int -> Bool
isPrime number = all (\divisor -> number `mod` divisor /= 0) (takeWhile (\divisor -> divisor * divisor <= number) [2 ..])

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let rows = lines fileContent
        instructions = map parseInstruction rows
        program = listArray (0, length instructions - 1) instructions
        part1Res = snd (run program 0 (-1))
        -- Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
        -- that set f to 0 when b is not prime, then add 1 to h and move b forward until it
        -- reaches c. So h ends as the count of non primes from b to c, in jumps of the
        -- value in the instruction before the last ("sub b -17").
        registers = fst (run program 1 8)
        jump = negate (read (last (words (rows !! (length rows - 2)))))
        b = registers Map.! 'b'
        c = registers Map.! 'c'
        part2Res = length (filter (not . isPrime) [b, b + jump .. c])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
