{-# LANGUAGE BangPatterns #-}

import Data.Array.Base (unsafeAt)
import Data.Array.Unboxed (UArray, listArray)
import Data.Bits (complement, rotateL, shiftL, shiftR, xor, (.&.), (.|.))
import qualified Data.ByteString as BS
import qualified Data.ByteString.Char8 as BS8
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import Data.Sequence (ViewL (..), viewl, (><))
import qualified Data.Sequence as Seq
import Data.Word (Word32, Word64)
import System.Environment (getArgs)

moves :: [(Char, Int, Int)]
moves = [('U', 0, -1), ('D', 0, 1), ('L', -1, 0), ('R', 1, 0)]

-- Breadth first: the first path to arrive is the shortest one, and every path
-- has to be followed to its end to find the longest
search :: String -> Seq.Seq (Int, Int, String) -> String -> Int -> (String, Int)
search passcode queue part1 part2 = case viewl queue of
    EmptyL -> (part1, part2)
    (x, y, path) :< rest
        -- The path ends as soon as it reaches the vault, and paths come out from shorter to longer
        | (x, y) == (3, 3) -> search passcode rest (if null part1 then path else part1) (length path)
        | otherwise -> search passcode (rest >< Seq.fromList next) part1 part2
      where
        digest = toHex (md5 (BS8.pack (passcode ++ path)))
        next =
            [ (newX, newY, path ++ [name])
            | ((name, dx, dy), door) <- zip moves digest
            , let newX = x + dx
                  newY = y + dy
            , newX >= 0 && newX < 4 && newY >= 0 && newY < 4
            , door `elem` "bcdef"
            ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let (part1Res, part2Res) = search fileContent (Seq.singleton (0, 0, "")) "" 0

    putStrLn ("Part 1 res: " ++ part1Res)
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
