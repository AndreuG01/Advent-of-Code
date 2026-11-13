import Data.Char (digitToInt, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

captcha :: String -> Int -> Int
captcha digits distance =
    sum [digitToInt a | (a, b) <- zip digits (drop distance (cycle digits)), a == b] -- the list is circular

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let part1Res = captcha fileContent 1
        part2Res = captcha fileContent (length fileContent `div` 2)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
