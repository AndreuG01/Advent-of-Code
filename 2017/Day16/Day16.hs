import Data.Char (isSpace)
import Data.List (dropWhileEnd, elemIndex, foldl', isInfixOf)
import Data.Maybe (fromJust)
import qualified Data.Set as Set
import System.Environment (getArgs)

data Move = Spin Int | Exchange Int Int | Partner Char Char

parseMove :: String -> Move
parseMove ('s' : spin) = Spin (read spin)
parseMove ('x' : positions) = Exchange (read a) (read b)
  where
    (a, _ : b) = break (== '/') positions
parseMove ('p' : a : _ : b : _) = Partner a b
parseMove move = error ("unknown move " ++ move)

swap :: Int -> Int -> String -> String
swap a b programs = [pick i program | (i, program) <- zip [0 ..] programs]
  where
    pick i program
        | i == a = programs !! b
        | i == b = programs !! a
        | otherwise = program

step :: String -> Move -> String
step programs (Spin spin)
    | spin < length programs = let (front, back) = splitAt (length programs - spin) programs in back ++ front
    | otherwise = programs
step programs (Exchange a b) = swap a b programs
step programs (Partner a b) = swap (fromJust (elemIndex a programs)) (fromJust (elemIndex b programs)) programs

dance :: [Move] -> String -> String
dance moves programs = foldl' (\current move -> forceString (step current move)) programs moves
  where
    forceString text = length text `seq` text

-- The dance repeats after a few rounds, so a billion dances need only the remainder
findOrders :: [Move] -> Set.Set String -> [String] -> String -> [String]
findOrders moves seen orders programs
    | programs `Set.member` seen = reverse orders
    | otherwise = findOrders moves (Set.insert programs seen) (programs : orders) (dance moves programs)

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn separator rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    -- The example dances with five programs instead of sixteen
    let size = if "example" `isInfixOf` path then 5 else 16
        start = take size ['a' ..]
        moves = map parseMove (splitOn ',' fileContent)
        orders = findOrders moves Set.empty [] start
        part1Res = dance moves start
        part2Res = orders !! (1000000000 `mod` length orders)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
