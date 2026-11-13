import Data.Bits (clearBit, complement, setBit, (.&.), (.|.))
import Data.Char (digitToInt, isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

-- Reads the mask as a binary number, with its X replaced
maskValue :: String -> Char -> Int
maskValue mask replacement = foldl' (\res char -> res * 2 + digitToInt (if char == 'X' then replacement else char)) 0 mask

floatingAddresses :: Int -> String -> [Int]
floatingAddresses address mask = foldl' addBit [address .|. maskValue mask '0'] (zip [0 ..] mask)
  where
    -- The 1s of the mask set bits and each X doubles the addresses
    addBit addresses (i, 'X') = let bit = length mask - 1 - i in map (`clearBit` bit) addresses ++ map (`setBit` bit) addresses
    addBit addresses _ = addresses

-- Runs the program, with the way a write with a mask changes the memory
runProgram :: (String -> Int -> Int -> Map.Map Int Int -> Map.Map Int Int) -> [String] -> Int
runProgram write program = sum (Map.elems memory)
  where
    (_, memory) = foldl' step ("", Map.empty) program
    step (mask, current) line
        | left == "mask" = (right, current)
        | otherwise = (mask, write mask (read (init (drop 4 left))) (read right) current)
      where
        [left, right] = splitOn " = " line

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let program = lines fileContent

        -- The 1s of the mask set bits, the 0s clear them
        writeValue mask address value = Map.insert address ((value .|. maskValue mask '0') .&. maskValue mask '1')
        part1Res = runProgram writeValue program

        -- Part 2: the mask now changes where the values go
        writeAddresses mask address value current = foldl' (\res floating -> Map.insert floating value res) current (floatingAddresses address mask)
        part2Res = runProgram writeAddresses program

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
