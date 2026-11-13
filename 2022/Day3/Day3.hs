import Data.Char (isLower, ord)
import System.Environment (getArgs)

priority :: Char -> Int
priority repeated
    | isLower repeated = ord repeated - ord 'a' + 1
    | otherwise = ord repeated - ord 'A' + 1 + 26

groupsOf3 :: [a] -> [[a]]
groupsOf3 (a : b : c : rest) = [a, b, c] : groupsOf3 rest
groupsOf3 _ = []

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- words <$> readFile path

    let part1Res = sum [priority (head [c | c <- c1, c `elem` c2]) | s <- fileContent, let (c1, c2) = splitAt (length s `div` 2) s]
        part2Res = sum [priority (head [c | c <- s1, c `elem` s2, c `elem` s3]) | [s1, s2, s3] <- groupsOf3 fileContent]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
