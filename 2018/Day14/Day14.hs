import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, getBounds, newArray, readArray, writeArray)
import Data.Char (digitToInt, intToDigit, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Returns (the ten scores after the first numRecipes, recipes before the target appears)
recipes :: Int -> [Int] -> (String, Int)
recipes numRecipes target = runST $ do
    initial <- newArray (0, 1023) 0 :: ST s (STUArray s Int Int)
    writeArray initial 0 3
    writeArray initial 1 7
    loop initial 2 0 1 0 0
  where
    targetLength = length target

    -- The scores live in an array that doubles when full
    append scores count score = do
        (_, top) <- getBounds scores
        scores' <-
            if count > top
                then do
                    bigger <- newArray (0, 2 * (top + 1) - 1) 0
                    mapM_ (\i -> readArray scores i >>= writeArray bigger i) [0 .. top]
                    return bigger
                else return scores
        writeArray scores' count score
        return scores'

    matches scores start = and <$> mapM (\(i, digit) -> (== digit) <$> readArray scores (start + i)) (zip [0 ..] target)

    -- matched = scores checked so far against the target
    loop scores count elf1 elf2 matched part2
        | part2 /= 0 && count >= numRecipes + 10 = do
            tenScores <- mapM (readArray scores) [numRecipes .. numRecipes + 9]
            return (map intToDigit tenScores, part2)
        | otherwise = do
            score1 <- readArray scores elf1
            score2 <- readArray scores elf2
            let total = score1 + score2
            (scores', count') <-
                if total >= 10
                    then do
                        s <- append scores count (total `div` 10)
                        s' <- append s (count + 1) (total `mod` 10)
                        return (s', count + 2)
                    else do
                        s <- append scores count total
                        return (s, count + 1)
            let elf1' = (elf1 + 1 + score1) `mod` count'
                elf2' = (elf2 + 1 + score2) `mod` count'

            -- A round can add two scores, so look at every new position
            let check m p
                    | p == 0 && m + targetLength <= count' = do
                        found <- matches scores' m
                        check (m + 1) (if found then m else 0)
                    | otherwise = return (m, p)
            (matched', part2') <- check matched part2
            loop scores' count' elf1' elf2' matched' part2'

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let (part1Res, part2Res) = recipes (read fileContent) (map digitToInt fileContent)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
