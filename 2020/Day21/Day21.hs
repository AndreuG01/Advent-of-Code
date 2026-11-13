import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', intercalate, isPrefixOf)
import qualified Data.Map as Map
import qualified Data.Set as Set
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

-- An allergen with only one ingredient left takes it from the others
assign :: Map.Map String (Set.Set String) -> Map.Map String String -> Map.Map String String
assign candidates found
    | Map.size found == Map.size candidates = found
    | otherwise = uncurry assign (foldl' step (candidates, found) (Map.keys candidates))
  where
    step (options, done) allergen = case Set.toList (options Map.! allergen) of
        [ingredient] -> (Map.map (Set.delete ingredient) options, Map.insert allergen ingredient done)
        _ -> (options, done)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
    let foods = [(words ingredients, splitOn ", " allergens) | line <- lines fileContent, let [ingredients, allergens] = splitOn " (contains " (init line)]

        -- An allergen can only be in the ingredients that all its foods share
        candidates = Map.fromListWith Set.intersection [(allergen, Set.fromList ingredients) | (ingredients, allergens) <- foods, allergen <- allergens]
        dangerous = Set.unions (Map.elems candidates)
        part1Res = length [ingredient | (ingredients, _) <- foods, ingredient <- ingredients, Set.notMember ingredient dangerous]

        -- Part 2: the map keeps the allergens sorted, so its values are already in order
        part2Res = intercalate "," (Map.elems (assign candidates Map.empty))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
