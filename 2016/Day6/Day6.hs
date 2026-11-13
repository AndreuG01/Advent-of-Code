import Data.Char (isSpace)
import Data.List (dropWhileEnd, nub, transpose)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- The most and the least common letter: ties go to the first and the last to appear
mostAndLeast :: String -> (Char, Char)
mostAndLeast column = (foldl1 more letters, foldl1 less letters)
  where
    counts = Map.fromListWith (+) [(letter, 1 :: Int) | letter <- column]
    letters = nub column
    count letter = counts Map.! letter
    more best letter = if count letter > count best then letter else best
    less best letter = if count letter <= count best then letter else best

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let letters = map mostAndLeast (transpose (lines fileContent))
        part1Res = map fst letters
        part2Res = map snd letters

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
