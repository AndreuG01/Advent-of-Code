import Data.Char (isSpace)
import Data.List (dropWhileEnd, isPrefixOf)
import qualified Data.Map as Map
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

-- e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
parseRule :: String -> (String, [(Int, String)])
parseRule line = (outer, bags)
  where
    [outer, inner] = splitOn " bags contain " (init line)
    bags
        | inner == "no other bags" = []
        | otherwise = [(read amount, first ++ " " ++ second) | bag <- splitOn ", " inner, let (amount : first : second : _) = words bag]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- rules[colour] = list of (amount, inner colour)
    let rules = Map.fromList (map parseRule (lines fileContent))

        -- A lazy map: each colour is worked out once, when it is first needed
        containsGold = Map.map (any (\(_, inner) -> inner == "shiny gold" || containsGold Map.! inner)) rules
        part1Res = length (filter id (Map.elems containsGold))

        bagsInside colour = sum [amount * (1 + bagsInside inner) | (amount, inner) <- rules Map.! colour]
        part2Res = bagsInside "shiny gold"

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
