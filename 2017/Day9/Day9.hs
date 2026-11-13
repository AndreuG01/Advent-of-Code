import System.Environment (getArgs)

-- Returns the score of the groups and the characters in the garbage
inGroups :: Int -> Int -> Int -> String -> (Int, Int)
inGroups _ !score !garbage [] = (score, garbage)
inGroups depth score garbage (char : rest) = case char of
    '<' -> inGarbage depth score garbage rest
    '{' -> inGroups (depth + 1) (score + depth + 1) garbage rest
    '}' -> inGroups (depth - 1) score garbage rest
    _ -> inGroups depth score garbage rest

inGarbage :: Int -> Int -> Int -> String -> (Int, Int)
inGarbage _ !score !garbage [] = (score, garbage)
inGarbage depth score garbage ('!' : rest) = inGarbage depth score garbage (drop 1 rest) -- skip the canceled character
inGarbage depth score garbage ('>' : rest) = inGroups depth score garbage rest
inGarbage depth score garbage (_ : rest) = inGarbage depth score (garbage + 1) rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let (part1Res, part2Res) = inGroups 0 0 0 fileContent

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
