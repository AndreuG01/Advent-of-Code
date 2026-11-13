import Control.Monad (foldM_, forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, getElems, newListArray, readArray, writeArray)
import Data.Bits (testBit, xor)
import Data.Char (isSpace, ord)
import Data.List (dropWhileEnd, foldl')
import qualified Data.Set as Set
import System.Environment (getArgs)

sparseHash :: [Int] -> [Int]
sparseHash lengths = runST $ do
    marks <- newListArray (0, 255) [0 .. 255] :: ST s (STUArray s Int Int)
    let twist (!position, !skip) len = do
            forM_ [0 .. len `div` 2 - 1] $ \i -> do
                let a = (position + i) `mod` 256
                    b = (position + len - 1 - i) `mod` 256
                markA <- readArray marks a
                markB <- readArray marks b
                writeArray marks a markB
                writeArray marks b markA
            return ((position + len + skip) `mod` 256, skip + 1)
    foldM_ (\state _ -> foldlM twist state lengths) (0, 0) [1 .. 64 :: Int]
    getElems marks
  where
    foldlM f start values = foldl (\acc value -> acc >>= (`f` value)) (return start) values

chunks :: Int -> [a] -> [[a]]
chunks _ [] = []
chunks size values = take size values : chunks size (drop size values)

-- The 128 bits of the hash, as booleans
knotHashBits :: String -> [Bool]
knotHashBits text = [testBit dense bit | dense <- denseHash, bit <- [7, 6 .. 0]]
  where
    denseHash = map (foldl' xor 0) (chunks 16 (sparseHash (map ord text ++ [17, 31, 73, 47, 23])))

-- Every used square that is still unseen starts a new region
countRegions :: Set.Set (Int, Int) -> Int
countRegions used
    | Set.null used = 0
    | otherwise = 1 + countRegions (used `Set.difference` flood (Set.singleton start) [start])
  where
    start = Set.findMin used
    flood region [] = region
    flood region ((r, c) : pending) =
        let next =
                [ square
                | square <- [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)]
                , square `Set.member` used
                , square `Set.notMember` region
                ]
         in flood (foldr Set.insert region next) (next ++ pending)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let used =
            Set.fromList
                [ (row, col)
                | row <- [0 .. 127]
                , (col, True) <- zip [0 ..] (knotHashBits (fileContent ++ "-" ++ show row))
                ]

    putStrLn ("Part 1 res: " ++ show (Set.size used))
    putStrLn ("Part 2 res: " ++ show (countRegions used))
