import System.Environment (getArgs)

-- Only the length is needed: the decompressed text itself would be too big
decompressedLength :: Bool -> String -> Int
decompressedLength _ [] = 0
decompressedLength recursive ('(' : rest) = times * repeated + decompressedLength recursive remaining
  where
    (marker, after) = break (== ')') rest
    (count, times) = case break (== 'x') marker of
        (a, _ : b) -> (read a, read b)
        _ -> (0, 0)
    (repeatedPart, remaining) = splitAt count (drop 1 after)
    repeated = if recursive then decompressedLength True repeatedPart else count
decompressedLength recursive (_ : rest) = 1 + decompressedLength recursive rest

main :: IO ()
main = do
    [path] <- getArgs
    text <- concat . words <$> readFile path -- whitespace is ignored

    let part1Res = decompressedLength False text
        part2Res = decompressedLength True text

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
