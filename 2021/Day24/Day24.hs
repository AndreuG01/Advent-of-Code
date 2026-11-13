import Data.List (sortOn)
import System.Environment (getArgs)

blockLength :: Int
blockLength = 18

numDigits :: Int
numDigits = 14

-- The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
-- Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
-- every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
findModelNumber :: [String] -> Bool -> String
findModelNumber fileContent largest = concatMap (show . snd) (sortOn fst (go 0 []))
  where
    number i offset = read (last (words (fileContent !! (i * blockLength + offset)))) :: Int

    -- The digits as (position, digit), in pairs found when a block pops
    go i stack
        | i == numDigits = []
        | number i 4 == 1 = go (i + 1) ((i, number i 15) : stack)
        | otherwise =
            let (previous, previousC) : rest = stack
                difference = previousC + number i 5 -- digit i = digit previous + difference
                previousDigit = if largest then min 9 (9 - difference) else max 1 (1 - difference)
             in (previous, previousDigit) : (i, previousDigit + difference) : go (i + 1) rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let part1Res = findModelNumber fileContent True
        part2Res = findModelNumber fileContent False

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
