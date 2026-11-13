import Data.Bits ((.&.))
import System.Environment (getArgs)

factorA, factorB, divisor, lowBits :: Int
factorA = 16807
factorB = 48271
divisor = 2147483647
lowBits = 0xFFFF

next :: Int -> Int -> Int
next factor value = value * factor `rem` divisor

-- Part 2: each generator only hands over multiples of a number
nextMultiple :: Int -> Int -> Int -> Int
nextMultiple factor multiple value
    | candidate `rem` multiple == 0 = candidate
    | otherwise = nextMultiple factor multiple candidate
  where
    candidate = next factor value

judge :: (Int -> Int) -> (Int -> Int) -> Int -> Int -> Int -> Int
judge nextA nextB rounds startA startB = go rounds startA startB 0
  where
    go 0 _ _ !matches = matches
    go left a b !matches =
        let newA = nextA a
            newB = nextB b
         in go (left - 1 :: Int) newA newB (if newA .&. lowBits == newB .&. lowBits then matches + 1 else matches)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let [startA, startB] = map (read . last . words) (lines fileContent)
        part1Res = judge (next factorA) (next factorB) 40000000 startA startB
        part2Res = judge (nextMultiple factorA 4) (nextMultiple factorB 8) 5000000 startA startB

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
