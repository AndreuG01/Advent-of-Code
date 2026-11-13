import System.Environment (getArgs)

-- A number is stored as its regular numbers in order, each as (value, depth)
type Number = [(Int, Int)]

parseNumber :: String -> Number
parseNumber = go 0
  where
    go _ [] = []
    go depth (char : rest)
        | char == '[' = go (depth + 1) rest
        | char == ']' = go (depth - 1) rest
        | char == ',' = go depth rest
        | otherwise = (read [char], depth) : go depth rest

addTo :: Int -> Number -> Number
addTo value ((number, depth) : rest) = (number + value, depth) : rest
addTo _ [] = []

explode :: Number -> Maybe Number
explode = go []
  where
    go before ((left, depth) : (right, _) : after)
        | depth > 4 = Just (reverse (addTo left before) ++ (0, 4) : addTo right after)
    go before (element : rest) = go (element : before) rest
    go _ [] = Nothing

split :: Number -> Maybe Number
split = go []
  where
    go before ((value, depth) : rest)
        | value >= 10 = Just (reverse before ++ (value `div` 2, depth + 1) : (value - value `div` 2, depth + 1) : rest)
        | otherwise = go ((value, depth) : before) rest
    go _ [] = Nothing

add :: Number -> Number -> Number
add first second = reduce [(value, depth + 1) | (value, depth) <- first ++ second]
  where
    -- Explodes always go first, splits only when there is nothing to explode
    reduce number = case explode number of
        Just exploded -> reduce exploded
        Nothing -> maybe number reduce (split number)

magnitude :: Number -> Int
magnitude [(value, _)] = value
magnitude number = magnitude (collapse number)
  where
    -- The deepest numbers always come in pairs
    deepest = maximum (map snd number)
    collapse ((a, depthA) : (b, depthB) : rest)
        | depthA == deepest && depthB == deepest = (3 * a + 2 * b, deepest - 1) : rest
    collapse (element : rest) = element : collapse rest
    collapse [] = []

main :: IO ()
main = do
    [path] <- getArgs
    numbers <- map parseNumber . lines <$> readFile path

    let part1Res = magnitude (foldl1 add numbers)
        part2Res = maximum [magnitude (add first second) | (i, first) <- zip [0 :: Int ..] numbers, (j, second) <- zip [0 ..] numbers, i /= j]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
