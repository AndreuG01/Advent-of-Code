import Data.Array.Unboxed
import Data.Bits (shiftR, xor)
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, intercalate)
import System.Environment (getArgs)

readValues :: String -> [Int]
readValues = map read . words . map (\char -> if isDigit char then char else ' ')

run :: UArray Int Int -> Int -> Int -> Int -> [Int]
run program = step 0
  where
    size = snd (bounds program) + 1
    step instructionCounter registerA registerB registerC
        | instructionCounter >= size = []
        | otherwise = case opcode of
            0 -> next (divide operand) registerB registerC
            1 -> next registerA (registerB `xor` operand) registerC
            2 -> next registerA (combo operand `mod` 8) registerC
            3 | registerA /= 0 -> step operand registerA registerB registerC
            4 -> next registerA (registerB `xor` registerC) registerC
            5 -> combo operand `mod` 8 : next registerA registerB registerC
            6 -> next registerA (divide operand) registerC
            7 -> next registerA registerB (divide operand)
            _ -> next registerA registerB registerC
      where
        opcode = program ! instructionCounter
        operand = program ! (instructionCounter + 1)
        next = step (instructionCounter + 2)
        combo 4 = registerA
        combo 5 = registerB
        combo 6 = registerC
        combo value = value
        divide value = let shift = combo value in if shift >= 63 then 0 else registerA `shiftR` shift

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let [registerA] = readValues (fileContent !! 0)
        [registerB] = readValues (fileContent !! 1)
        [registerC] = readValues (fileContent !! 2)
        programList = readValues (fileContent !! 4)
        program = listArray (0, length programList - 1) programList :: UArray Int Int

    putStrLn ("Part 1 res: " ++ intercalate "," (map show (run program registerA registerB registerC)))

    -- Part 2: the program is a loop that outputs one value and then divides A by
    -- 8 (adv 3) until A is 0. So the last output only depends on the highest 3
    -- bits of A, the one before it on the next 3 bits, and so on. Build A from
    -- the end of the program backwards, 3 bits at a time, keeping every value
    -- whose output matches the tail of the program seen so far.
    let wantedTails = [drop i programList | i <- reverse [0 .. length programList - 1]]
        extend candidates wanted = [value | candidate <- candidates, bits <- [0 .. 7], let value = candidate * 8 + bits, run program value registerB registerC == wanted]
        candidates = filter (> 0) (foldl extend [0] wantedTails)

    if null candidates
        then putStrLn "Part 2: no value of A makes this program output itself"
        else putStrLn ("Part 2 res: " ++ show (minimum candidates))
