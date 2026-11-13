import Data.Array.Unboxed (UArray, listArray, (!))
import Data.Bits (complement, rotateL, shiftL, shiftR, xor, (.&.), (.|.))
import Data.Char (isSpace, ord)
import Data.List (foldl')
import Data.Word (Word32, Word8)
import System.Environment (getArgs)

-- Haskell's base has no MD5: only the first word of the digest is needed here
data Md5State = Md5State !Word32 !Word32 !Word32 !Word32

kTable :: UArray Int Word32
kTable = listArray (0, 63) [floor (abs (sin (fromIntegral i + 1 :: Double)) * 4294967296) | i <- [0 .. 63 :: Int]]

shiftTable :: UArray Int Int
shiftTable = listArray (0, 63) (concatMap (concat . replicate 4) [[7, 12, 17, 22], [5, 9, 14, 20], [4, 11, 16, 23], [6, 10, 15, 21]])

-- First word of the MD5 digest of a message under 56 bytes, which fits in one block
md5FirstWord :: [Word8] -> Word32
md5FirstWord message = 0x67452301 + resA
  where
    size = length message
    padded = message ++ [0x80] ++ replicate (55 - size) 0 ++ [fromIntegral ((size * 8) `shiftR` (8 * i)) | i <- [0 .. 7]]
    toWords (b0 : b1 : b2 : b3 : rest) =
        (fromIntegral b0 .|. fromIntegral b1 `shiftL` 8 .|. fromIntegral b2 `shiftL` 16 .|. fromIntegral b3 `shiftL` 24) : toWords rest
    toWords _ = []
    m = listArray (0, 15) (toWords padded) :: UArray Int Word32
    Md5State resA _ _ _ = foldl' step (Md5State 0x67452301 0xefcdab89 0x98badcfe 0x10325476) [0 .. 63]
    step (Md5State a b c d) i = Md5State d next b c
      where
        (f, g)
            | i < 16 = ((b .&. c) .|. (complement b .&. d), i)
            | i < 32 = ((d .&. b) .|. (complement d .&. c), (5 * i + 1) `mod` 16)
            | i < 48 = (b `xor` c `xor` d, (3 * i + 5) `mod` 16)
            | otherwise = (c `xor` (b .|. complement d), (7 * i) `mod` 16)
        next = b + rotateL (a + f + kTable ! i + m ! g) (shiftTable ! i)

-- The first word holds the first 4 bytes of the digest, lowest byte first
startsWithZeros :: Int -> Word32 -> Bool
startsWithZeros 5 word = word .&. 0x00F0FFFF == 0
startsWithZeros _ word = word .&. 0x00FFFFFF == 0

firstCount :: String -> Int -> Int -> Int
firstCount key zeros count
    | startsWithZeros zeros (md5FirstWord (map (fromIntegral . ord) (key ++ show count))) = count
    | otherwise = firstCount key zeros (count + 1)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . isSpace) <$> readFile path

    let part1Res = firstCount fileContent 5 1
        -- Six zeros also start with five, so the search can go on from part 1
        part2Res = firstCount fileContent 6 part1Res

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
