import System.Environment (getArgs)

splitOn :: Char -> String -> [String]
splitOn sep s = case break (== sep) s of
    (part, []) -> [part]
    (part, _ : rest) -> part : splitOn sep rest

-- (wrapping paper, ribbon) for one present
present :: String -> (Int, Int)
present elem = (paper, ribbon)
  where
    [l, w, h] = map read (splitOn 'x' elem)
    aSide1 = l * w
    aSide2 = w * h
    aSide3 = h * l
    pSide1 = 2 * l + 2 * w
    pSide2 = 2 * w + 2 * h
    pSide3 = 2 * h + 2 * l
    paper = 2 * aSide1 + 2 * aSide2 + 2 * aSide3 + minimum [aSide2, aSide1, aSide3]
    ribbon = minimum [pSide1, pSide2, pSide3] + l * w * h

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let presents = map present fileContent
        part1Res = sum (map fst presents)
        part2Res = sum (map snd presents)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
