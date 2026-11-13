import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

-- reactions[chemical] = (quantity made, [(quantity needed, ingredient), ...])
type Reactions = Map String (Int, [(Int, String)])

parseAmount :: String -> (Int, String)
parseAmount text = let [amount, name] = words text in (read amount, name)

oreFor :: Reactions -> Int -> Int
oreFor reactions fuel = go 0 Map.empty [(fuel, "FUEL")]
  where
    go ore _ [] = ore
    go ore leftovers ((amount, chemical) : pending)
        | chemical == "ORE" = go (ore + amount) leftovers pending
        | needed == 0 = go ore (Map.insert chemical (stored - used) leftovers) pending
        | otherwise =
            let (quantity, ingredients) = reactions Map.! chemical
                times = (needed + quantity - 1) `div` quantity
                newLeftovers = Map.insert chemical (stored - used + times * quantity - needed) leftovers
                -- Last in, first out, like the Python stack
                newPending = reverse [(ingredientAmount * times, ingredient) | (ingredientAmount, ingredient) <- ingredients] ++ pending
             in go ore newLeftovers newPending
      where
        stored = Map.findWithDefault 0 chemical leftovers
        used = min amount stored
        needed = amount - used

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let reactions = Map.fromList
            [ (chemical, (quantity, map parseAmount (splitOn ',' ingredients)))
            | line <- lines fileContent
            , let (ingredients, rest) = breakOn " => " line
            , let (quantity, chemical) = parseAmount rest
            ]
        breakOn separator text = go "" text
          where
            go before after@(char : others)
                | take (length separator) after == separator = (reverse before, drop (length separator) after)
                | otherwise = go (char : before) others
            go before [] = (reverse before, "")

        part1Res = oreFor reactions 1

        -- The ore grows with the fuel, so binary search the most fuel we can pay for
        available = 1000000000000
        search low high
            | low >= high = low
            | oreFor reactions middle <= available = search middle high
            | otherwise = search low (middle - 1)
          where
            middle = (low + high + 1) `div` 2
        part2Res = search 1 available

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
