import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, newListArray, readArray, writeArray)
import System.Environment (getArgs)

countSteps :: [Int] -> Bool -> Int
countSteps start strange = runST $ do
    let size = length start
    offsets <- newListArray (0, size - 1) start :: ST s (STUArray s Int Int)
    let walk !position !steps
            | position < 0 || position >= size = return steps
            | otherwise = do
                jump <- readArray offsets position
                writeArray offsets position (if strange && jump >= 3 then jump - 1 else jump + 1)
                walk (position + jump) (steps + 1)
    walk 0 (0 :: Int)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let offsets = map read (lines fileContent)

    putStrLn ("Part 1 res: " ++ show (countSteps offsets False))
    putStrLn ("Part 2 res: " ++ show (countSteps offsets True))
