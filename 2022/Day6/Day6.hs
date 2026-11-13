import Data.List (nub)
import System.Environment (getArgs)

findMarker :: String -> Int -> Int
findMarker s size = head ([i + size | i <- [0 .. length s - size - 1], let window = take size (drop i s), length (nub window) == size] ++ [0])

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    -- The example has several signals, one per line
    mapM_
        ( \line -> do
            putStrLn ("Part 1 res: " ++ show (findMarker line 4))
            putStrLn ("Part 2 res: " ++ show (findMarker line 14))
        )
        fileContent
