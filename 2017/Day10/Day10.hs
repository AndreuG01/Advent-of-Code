import Control.Monad (foldM, foldM_, forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, getElems, newListArray, readArray, writeArray)
import Data.Bits (xor)
import Data.Char (isSpace, ord)
import Data.List (dropWhileEnd, foldl', isInfixOf)
import System.Environment (getArgs)
import Text.Printf (printf)

knotRound :: STUArray s Int Int -> Int -> [Int] -> (Int, Int) -> ST s (Int, Int)
knotRound marks size lengths start = foldM twist start lengths
  where
    twist (!position, !skip) len = do
        forM_ [0 .. len `div` 2 - 1] $ \i -> do
            let a = (position + i) `mod` size
                b = (position + len - 1 - i) `mod` size
            markA <- readArray marks a
            markB <- readArray marks b
            writeArray marks a markB
            writeArray marks b markA
        return ((position + len + skip) `mod` size, skip + 1)

singleRound :: Int -> [Int] -> [Int]
singleRound size lengths = runST $ do
    marks <- newListArray (0, size - 1) [0 .. size - 1] :: ST s (STUArray s Int Int)
    _ <- knotRound marks size lengths (0, 0)
    getElems marks

sparseHash :: [Int] -> [Int]
sparseHash lengths = runST $ do
    marks <- newListArray (0, 255) [0 .. 255] :: ST s (STUArray s Int Int)
    foldM_ (\state _ -> knotRound marks 256 lengths state) (0, 0) [1 .. 64 :: Int]
    getElems marks

chunks :: Int -> [a] -> [[a]]
chunks _ [] = []
chunks size values = take size values : chunks size (drop size values)

knotHash :: String -> String
knotHash text = concatMap (printf "%02x" . foldl' xor 0) (chunks 16 marks)
  where
    marks = sparseHash (map ord text ++ [17, 31, 73, 47, 23])

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn separator rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    -- The example uses a list of 5 marks instead of 256
    let size = if "example" `isInfixOf` path then 5 else 256
        first : second : _ = singleRound size (map read (splitOn ',' fileContent))

    putStrLn ("Part 1 res: " ++ show (first * second))
    putStrLn ("Part 2 res: " ++ knotHash fileContent)
