import Data.Bits ((.&.), (.|.))
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

fromBool :: Bool -> Int
fromBool b = if b then 1 else 0

operations :: Map.Map String ([Int] -> Int -> Int -> Int)
operations =
    Map.fromList
        [ ("addr", \r a b -> r !! a + r !! b)
        , ("addi", \r a b -> r !! a + b)
        , ("mulr", \r a b -> r !! a * r !! b)
        , ("muli", \r a b -> r !! a * b)
        , ("banr", \r a b -> r !! a .&. r !! b)
        , ("bani", \r a b -> r !! a .&. b)
        , ("borr", \r a b -> r !! a .|. r !! b)
        , ("bori", \r a b -> r !! a .|. b)
        , ("setr", \r a _ -> r !! a)
        , ("seti", \_ a _ -> a)
        , ("gtir", \r a b -> fromBool (a > r !! b))
        , ("gtri", \r a b -> fromBool (r !! a > b))
        , ("gtrr", \r a b -> fromBool (r !! a > r !! b))
        , ("eqir", \r a b -> fromBool (a == r !! b))
        , ("eqri", \r a b -> fromBool (r !! a == b))
        , ("eqrr", \r a b -> fromBool (r !! a == r !! b))
        ]

setRegister :: Int -> Int -> [Int] -> [Int]
setRegister index value registers = [if i == index then value else r | (i, r) <- zip [0 ..] registers]

sumOfDivisors :: Int -> Int
sumOfDivisors number = sum [i | i <- [1 .. number], number `mod` i == 0]

run :: Int -> [(String, Int, Int, Int)] -> Int -> Int
run ipRegister program firstRegister = go [firstRegister, 0, 0, 0, 0, 0] 0 (0 :: Int)
  where
    go registers ip steps
        | ip < 0 || ip >= length program = registers !! 0
        -- The program jumps to the end to prepare a number, comes back to
        -- instruction 1 and then adds up the divisors of that number with two
        -- nested loops: far too slow to run, so do it directly
        | ip == 1 && steps > 1 = sumOfDivisors (maximum registers)
        | otherwise =
            let withIp = setRegister ipRegister ip registers
                (name, a, b, c) = program !! ip
                result = setRegister c ((operations Map.! name) withIp a b) withIp
             in go result (result !! ipRegister + 1) (steps + 1)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let (ipLine : programLines) = lines fileContent
        ipRegister = read (words ipLine !! 1)
        program = [(name, read a, read b, read c) | line <- programLines, let [name, a, b, c] = words line]

        part1Res = run ipRegister program 0
        part2Res = run ipRegister program 1

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
