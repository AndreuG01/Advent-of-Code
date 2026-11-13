import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Whether the password follows the policy of part 1 and of part 2
check :: String -> (Bool, Bool)
check line = (low <= count && count <= high, (password !! (low - 1) == letter) /= (password !! (high - 1) == letter))
  where
    -- e.g. "1-3 a: abcde"
    [policy, letterPart, password] = words line
    (lowText, _ : highText) = break (== '-') policy
    low = read lowText
    high = read highText
    letter = head letterPart
    count = length (filter (== letter) password)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let checks = map check (lines fileContent)
        part1Res = length (filter fst checks)
        -- The positions start at 1, and exactly one of them can have the letter
        part2Res = length (filter snd checks)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
