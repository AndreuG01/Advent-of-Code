{-# LANGUAGE BangPatterns #-}

import Data.Array.Base (unsafeAt)
import Data.Array.Unboxed (UArray, listArray)
import Data.Bits (complement, rotateL, shiftL, shiftR, xor, (.&.), (.|.))
import qualified Data.ByteString as BS
import qualified Data.ByteString.Char8 as BS8
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isInfixOf, tails)
import Data.Word (Word32, Word64)
import System.Environment (getArgs)

-- The MD5 of a hash written in hex: 32 characters always fit in one block
stretchOnce :: Digest -> Digest
stretchOnce digest = md5Block md5Start (listArray (0, 15) (map hexWord [0 .. 7] ++ [0x80, 0, 0, 0, 0, 0, 256, 0]))
  where
    bytes = listArray (0, 15) (digestBytes digest) :: UArray Int Word32
    hexChar n = if n < 10 then 48 + n else 87 + n
    -- A word holds the four characters of two bytes
    hexWord i =
        let first = unsafeAt bytes (2 * i)
            second = unsafeAt bytes (2 * i + 1)
         in hexChar (first `shiftR` 4) .|. hexChar (first .&. 15) `shiftL` 8 .|. hexChar (second `shiftR` 4) `shiftL` 16 .|. hexChar (second .&. 15) `shiftL` 24

applyTimes :: Int -> (a -> a) -> a -> a
applyTimes 0 _ !x = x
applyTimes n f !x = applyTimes (n - 1) f (f x)

firstTriplet :: String -> Maybe Char
firstTriplet hash = case [a | (a : b : c : _) <- tails hash, a == b, b == c] of
    (a : _) -> Just a -- only the first triplet counts
    [] -> Nothing

find64thKey :: String -> Int -> Int
find64thKey salt stretch = keys !! 63
  where
    -- A lazy list keeps each hash, needed by the next 1000 indices, until it's passed
    hashes = [toHex (applyTimes stretch stretchOnce (md5 (BS8.pack (salt ++ show index)))) | index <- [0 :: Int ..]]
    keys =
        [ index
        | (index, hash : next) <- zip [0 ..] (tails hashes)
        , Just char <- [firstTriplet hash]
        , any (replicate 5 char `isInfixOf`) (take 1000 next)
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let part1Res = find64thKey fileContent 0
        part2Res = find64thKey fileContent 2016

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- MD5, as GHC ships no hashes
type Digest = (Word32, Word32, Word32, Word32)

md5Constants :: UArray Int Word32
md5Constants = listArray (0, 63) [floor (abs (sin (fromIntegral i + 1 :: Double)) * 4294967296) | i <- [0 .. 63 :: Int]]

md5Shifts :: UArray Int Int
md5Shifts = listArray (0, 63) (concatMap (concat . replicate 4) [[7, 12, 17, 22], [5, 9, 14, 20], [4, 11, 16, 23], [6, 10, 15, 21]])

md5Block :: Digest -> UArray Int Word32 -> Digest
md5Block (a0, b0, c0, d0) block = go 0 a0 b0 c0 d0
  where
    go :: Int -> Word32 -> Word32 -> Word32 -> Word32 -> Digest
    go !i !a !b !c !d
        | i == 64 = (a0 + a, b0 + b, c0 + c, d0 + d)
        | otherwise =
            let mix
                    | i < 16 = (b .&. c) .|. (complement b .&. d)
                    | i < 32 = (d .&. b) .|. (complement d .&. c)
                    | i < 48 = b `xor` c `xor` d
                    | otherwise = c `xor` (b .|. complement d)
                word
                    | i < 16 = i
                    | i < 32 = (5 * i + 1) .&. 15
                    | i < 48 = (3 * i + 5) .&. 15
                    | otherwise = (7 * i) .&. 15
                total = a + mix + unsafeAt md5Constants i + unsafeAt block word
             in go (i + 1) d (b + rotateL total (unsafeAt md5Shifts i)) b c

md5Start :: Digest
md5Start = (0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476)

md5 :: BS.ByteString -> Digest
md5 message = foldl' md5Block md5Start blocks
  where
    -- The message, a 1 bit, zeros and the bit length, in blocks of 64 bytes
    size = BS.length message
    bits = fromIntegral size * 8 :: Word64
    padded =
        BS.concat
            [ message
            , BS.singleton 0x80
            , BS.replicate ((55 - size) `mod` 64) 0
            , BS.pack [fromIntegral (bits `shiftR` (8 * k)) | k <- [0 .. 7]]
            ]
    blocks = [listArray (0, 15) [wordAt (start + 4 * i) | i <- [0 .. 15]] | start <- [0, 64 .. BS.length padded - 1]]
    wordAt j = foldr (\k acc -> acc `shiftL` 8 .|. fromIntegral (BS.index padded (j + k))) 0 [0 .. 3]

digestBytes :: Digest -> [Word32]
digestBytes (a, b, c, d) = [(w `shiftR` (8 * k)) .&. 255 | w <- [a, b, c, d], k <- [0 .. 3]]

hexDigit :: Word32 -> Char
hexDigit n = "0123456789abcdef" !! fromIntegral n

toHex :: Digest -> String
toHex digest = concat [[hexDigit (byte `shiftR` 4), hexDigit (byte .&. 15)] | byte <- digestBytes digest]
