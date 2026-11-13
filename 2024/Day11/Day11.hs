import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as M
import System.Environment (getArgs)

-- The order of the stones never matters, only how many there are of each
-- number, so blink on the counts instead of on every stone
blinkStone :: Int -> [Int]
blinkStone 0 = [1]
blinkStone stone
    | even (length digits) = [read left, read right]
    | otherwise = [stone * 2024]
  where
    digits = show stone
    (left, right) = splitAt (length digits `div` 2) digits

blink :: M.Map Int Int -> M.Map Int Int
blink stones = M.fromListWith (+) [(new, count) | (stone, count) <- M.toList stones, new <- blinkStone stone]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let stones = M.fromListWith (+) [(read stone, 1) | stone <- words fileContent]
        blinks = iterate blink stones

        part1Res = sum (M.elems (blinks !! 25))
        part2Res = sum (M.elems (blinks !! 75))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
