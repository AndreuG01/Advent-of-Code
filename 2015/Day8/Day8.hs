import System.Environment (getArgs)

-- Characters the line stands for, once the quotes and escapes are read
memoryLength :: String -> Int
memoryLength = count . init . drop 1
  where
    count ('\\' : 'x' : _ : _ : rest) = 1 + count rest
    count ('\\' : _ : rest) = 1 + count rest
    count (_ : rest) = 1 + count rest
    count [] = 0

-- Length of the line encoded again: new quotes, and " and \ get escaped
encodedLength :: String -> Int
encodedLength line = length line + 2 + length (filter (`elem` "\"\\") line)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- words <$> readFile path

    let part1Res = sum [length line - memoryLength line | line <- fileContent]
        part2Res = sum [encodedLength line - length line | line <- fileContent]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
