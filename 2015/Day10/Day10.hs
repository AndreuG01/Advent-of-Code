import Data.Char (isSpace)
import Data.List (group)
import System.Environment (getArgs)

lookAndSay :: String -> String
lookAndSay = concatMap (\run -> show (length run) ++ take 1 run) . group

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . isSpace) <$> readFile path

    -- Each sequence is read once and streamed into the next, so only part 1's stays in memory
    let seq40 = iterate lookAndSay fileContent !! 40
        seq50 = iterate lookAndSay seq40 !! 10

    putStrLn ("Part 1 res: " ++ show (length seq40))
    putStrLn ("Part 2 res: " ++ show (length seq50))
