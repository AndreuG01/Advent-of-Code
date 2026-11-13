import Data.List (isInfixOf, subsequences)
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    nums <- map read . words <$> readFile path

    let target = if "example" `isInfixOf` path then 25 else 150 :: Int
        -- subsequences works by position, so two containers of the same size stay different
        matching = filter ((== target) . sum) (subsequences nums)
        bySize = [length (filter ((== size) . length) matching) | size <- [1 .. length nums]]
        part1Res = length matching
        -- Part 2: sizes go up, so the first size with a match is the minimum
        part2Res = case filter (/= 0) bySize of
            (count : _) -> count
            [] -> 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
