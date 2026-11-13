import System.Environment (getArgs)

maxBalls :: String -> Int
maxBalls "red" = 12
maxBalls "green" = 13
maxBalls _ = 14

-- Splits a text on any of the given characters
splitOnAny :: String -> String -> [String]
splitOnAny seps text = case break (`elem` seps) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOnAny seps rest

-- (game id, every (number of balls, color) shown)
parseGame :: String -> (Int, [(Int, String)])
parseGame line = (read (drop (length "Game ") game), map parseItem (splitOnAny ";," sets))
  where
    (game, _ : sets) = break (== ':') line
    parseItem item = let [numBalls, color] = words item in (read numBalls, color)

main :: IO ()
main = do
    [path] <- getArgs
    games <- map parseGame . lines <$> readFile path

    let valid items = all (\(numBalls, color) -> numBalls <= maxBalls color) items
        most items color = maximum (0 : [numBalls | (numBalls, other) <- items, other == color])
        part1Res = sum [gameId | (gameId, items) <- games, valid items]
        part2Res = sum [most items "blue" * most items "green" * most items "red" | (_, items) <- games]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
