import Data.Char (isDigit)
import System.Environment (getArgs)

data Packet = Number Int | List [Packet]

parse :: String -> (Packet, String)
parse ('[' : rest) = items rest []
  where
    items (']' : r) acc = (List (reverse acc), r)
    items (',' : r) acc = items r acc
    items r acc = let (packet, r') = parse r in items r' (packet : acc)
parse text = let (digits, rest) = span isDigit text in (Number (read digits), rest)

packet :: String -> Packet
packet = fst . parse

-- LT if a goes first, GT if b goes first, EQ if they are the same
comparePackets :: Packet -> Packet -> Ordering
comparePackets (Number a) (Number b) = compare a b
comparePackets (Number a) b = comparePackets (List [Number a]) b
comparePackets a (Number b) = comparePackets a (List [Number b])
comparePackets (List as) (List bs) = case dropWhile (== EQ) (zipWith comparePackets as bs) of
    (res : _) -> res
    [] -> compare (length as) (length bs)

pairs :: [a] -> [(a, a)]
pairs (a : b : rest) = (a, b) : pairs rest
pairs _ = []

main :: IO ()
main = do
    [path] <- getArgs
    packets <- map packet . words <$> readFile path

    let part1Res = sum [index | (index, (a, b)) <- zip [1 ..] (pairs packets), comparePackets a b == LT]
        -- No need to sort: a divider's position is how many packets go before it
        before divider = length [() | p <- packets, comparePackets p (packet divider) == LT]
        part2Res = (1 + before "[[2]]") * (2 + before "[[6]]")

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
