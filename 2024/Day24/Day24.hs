import Data.Bits (shiftL, shiftR, xor, (.&.), (.|.))
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', intercalate)
import qualified Data.Map as M
import qualified Data.Set as S
import Data.Word (Word64)
import System.Environment (getArgs)

data Gate = Gate {inputA :: String, op :: String, inputB :: String}

type Gates = M.Map String Gate

operation :: String -> Int -> Int -> Int
operation "AND" a b = a .&. b
operation "OR" a b = a .|. b
operation _ a b = a `xor` b

isInput :: String -> Bool
isInput wire = take 1 wire `elem` ["x", "y"]

firstBit :: String -> String -> Bool
firstBit a b = (a == "x00" && b == "y00") || (a == "y00" && b == "x00")

wireName :: Char -> Int -> String
wireName prefix i = prefix : (if i < 10 then '0' : show i else show i)

findSuspects :: Gates -> String -> [String]
findSuspects gates lastZ = S.toAscList (S.fromList [out | (out, gate) <- M.toList gates, suspect out gate])
  where
    -- wire -> operations of the gates that read it
    readers = M.fromListWith S.union [(wire, S.singleton (op gate)) | gate <- M.elems gates, wire <- [inputA gate, inputB gate]]
    readersOf wire = M.findWithDefault S.empty wire readers
    suspect out (Gate a o b) =
        let isZ = take 1 out == "z"
         in -- Every output bit is an XOR except the last one, which is the final carry
            (isZ && out /= lastZ && o /= "XOR")
                || (out == lastZ && o /= "OR")
                -- An XOR of two internal wires can only be the one producing a z bit
                || (o == "XOR" && not (isInput a) && not isZ)
                -- The partial sum of x_i and y_i has to go into the XOR of the next level
                || (o == "XOR" && isInput a && not (firstBit a b) && not (S.member "XOR" (readersOf out)))
                -- Both carry halves are only combined by an OR (except bit 0, whose
                -- carry goes straight into bit 1)
                || (o == "AND" && not (firstBit a b) && readersOf out /= S.singleton "OR")

-- A bad swap can create a loop, which a correct adder never has: -1 reports it
evaluate :: Gates -> M.Map String Int -> String -> Int -> (Int, M.Map String Int)
evaluate gates values wire depth = case M.lookup wire values of
    Just known -> (known, values)
    Nothing
        | depth > M.size gates -> (-1, values)
        | otherwise ->
            let Gate a o b = gates M.! wire
                (valueA, valuesA) = evaluate gates values a (depth + 1)
                (valueB, valuesB) = evaluate gates valuesA b (depth + 1)
                result = operation o valueA valueB
             in if valueA < 0
                    then (-1, valuesA)
                    else
                        if valueB < 0
                            then (-1, valuesB)
                            else (result, M.insert wire result valuesB)

add :: Int -> Gates -> Int -> Int -> Int
add numXWires gates x y = go 0 0 initial
  where
    initial = M.fromList (concat [[(wireName 'x' i, x `shiftR` i .&. 1), (wireName 'y' i, y `shiftR` i .&. 1)] | i <- [0 .. numXWires - 1]])
    go i total values
        | i > numXWires = total
        | otherwise = case evaluate gates values (wireName 'z' i) 0 of
            (bit, values')
                | bit < 0 -> -1
                | otherwise -> go (i + 1) (total .|. (bit `shiftL` i)) values'

-- xorshift, as any source of test numbers will do
xorshift :: Word64 -> Word64
xorshift state0 = state2 `xor` (state2 `shiftL` 17)
  where
    state1 = state0 `xor` (state0 `shiftL` 13)
    state2 = state1 `xor` (state1 `shiftR` 7)

addsCorrectly :: Int -> Gates -> Bool
addsCorrectly numXWires gates = and [add numXWires gates x y == x + y | (x, y) <- tests]
  where
    limit = (1 `shiftL` numXWires) - 1
    randoms = [fromIntegral random .&. limit | random <- drop 1 (iterate xorshift 88172645463325252)]
    pairs (a : b : rest) = (a, b) : pairs rest
    pairs _ = []
    tests = [(limit, 1), (limit, limit), (0, 0)] ++ take 30 (pairs randoms)

-- Tries every way of splitting the wires into pairs, swapping them on top of the circuit
somePairingWorks :: Int -> [String] -> Gates -> Bool
somePairingWorks numXWires [] swapped = addsCorrectly numXWires swapped
somePairingWorks numXWires (first : items) swapped =
    or
        [ somePairingWorks numXWires (take i items ++ drop (i + 1) items) next
        | (i, other) <- zip [0 ..] items
        , let next = M.insert first (swapped M.! other) (M.insert other (swapped M.! first) swapped)
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let (valueLines, rest) = break null fileContent
        initial = M.fromList [(takeWhile (/= ':') wire, read bit) | line <- valueLines, let [wire, bit] = words line] -- "x00: 1"
        gates = M.fromList [(out, Gate a o b) | line <- drop 1 rest, let [a, o, b, _, out] = words line] -- "x00 AND y00 -> z00"

        -- There are no loops, so a wire's value can be worked out by first
        -- working out the inputs of the gate that drives it. The map is lazy, so
        -- every value refers to the ones it needs.
        values = M.union initial (M.map (\(Gate a o b) -> operation o (values M.! a) (values M.! b)) gates)

        -- z00 is the least significant bit
        zWires = [wire | wire <- M.keys gates, take 1 wire == "z"]
        part1Res = foldl' (.|.) 0 [(values M.! wire) `shiftL` read (drop 1 wire) | wire <- zWires]

    putStrLn ("Part 1 res: " ++ show part1Res)

    -- Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
    -- is built from the same five gates:
    --   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
    --   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
    --   direct carry OR chained carry -> carry_out
    -- A swapped output wire breaks that pattern, so look for gates whose output
    -- isn't used the way its type requires.
    let numXWires = length [wire | wire <- M.keys initial, take 1 wire == "x"]
        suspects = findSuspects gates (wireName 'z' numXWires)

    -- An adder has one output bit per input bit plus the final carry; the
    -- examples don't, so there's nothing to fix in them
    if length zWires /= numXWires + 1
        then putStrLn "Part 2: this circuit isn't an adder"
        else -- Double check the suspects by finding the swaps that make it add correctly
            if somePairingWorks numXWires suspects gates
                then putStrLn ("Part 2 res: " ++ intercalate "," suspects)
                else putStrLn "Part 2: no pairing of the suspicious wires makes the circuit add correctly"
