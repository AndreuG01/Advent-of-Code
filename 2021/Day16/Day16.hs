import Data.Char (digitToInt)
import Data.List (foldl')
import System.Environment (getArgs)

groupLength :: Int
groupLength = 5

hexToBits :: Char -> String
hexToBits char = [if odd (digitToInt char `div` 2 ^ bit) then '1' else '0' | bit <- [3, 2, 1, 0 :: Int]]

readBits :: Int -> String -> (Int, String)
readBits amount bits = (foldl' (\value bit -> value * 2 + digitToInt bit) 0 (take amount bits), drop amount bits)

readLiteral :: Int -> String -> (Int, String)
readLiteral value bits =
    let (flag, afterFlag) = readBits 1 bits
        (group, rest) = readBits (groupLength - 1) afterFlag
        newValue = value * 16 + group
     in if flag == 0 then (newValue, rest) else readLiteral newValue rest

applyOperation :: Int -> [Int] -> Int
applyOperation packetId values = case packetId of
    0 -> sum values
    1 -> product values
    2 -> minimum values
    3 -> maximum values
    5 -> fromEnum (first > second)
    6 -> fromEnum (first < second)
    _ -> fromEnum (first == second)
  where
    first = head values
    second = values !! 1

-- Reads one packet: the sum of its versions, its value and the bits after it
readPacket :: String -> (Int, Int, String)
readPacket bits
    | packetId == 4 = let (value, rest) = readLiteral 0 afterId in (version, value, rest)
    | lengthType == 0 =
        let (subLength, afterLength) = readBits 15 afterType
            (subBits, rest) = splitAt subLength afterLength
            (versions, values) = readAll subBits
         in (version + versions, applyOperation packetId values, rest)
    | otherwise =
        let (amount, afterAmount) = readBits 11 afterType
            (versions, values, rest) = readAmount amount afterAmount
         in (version + versions, applyOperation packetId values, rest)
  where
    (version, afterVersion) = readBits 3 bits
    (packetId, afterId) = readBits 3 afterVersion
    (lengthType, afterType) = readBits 1 afterId

readAll :: String -> (Int, [Int])
readAll [] = (0, [])
readAll bits =
    let (version, value, rest) = readPacket bits
        (versions, values) = readAll rest
     in (version + versions, value : values)

readAmount :: Int -> String -> (Int, [Int], String)
readAmount 0 bits = (0, [], bits)
readAmount amount bits =
    let (version, value, rest) = readPacket bits
        (versions, values, remaining) = readAmount (amount - 1) rest
     in (version + versions, value : values, remaining)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let (part1Res, part2Res, _) = readPacket (concatMap hexToBits (head fileContent))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
