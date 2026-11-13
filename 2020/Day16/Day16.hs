import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf)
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

-- (low 1, high 1, low 2, high 2)
type Rule = (Int, Int, Int, Int)

-- e.g. "class: 1-3 or 5-7"
parseRule :: String -> (String, Rule)
parseRule line = (field, (a, b, c, d))
  where
    [field, ranges] = splitOn ": " line
    [a, b, c, d] = map read (concatMap (splitOn "-") (splitOn " or " ranges))

fits :: Int -> Rule -> Bool
fits value (a, b, c, d) = (a <= value && value <= b) || (c <= value && value <= d)

-- A field with only one position left takes it from the others
assign :: [String] -> Map.Map String (Set.Set Int) -> Map.Map String Int -> Map.Map String Int
assign fields candidates positions
    | Map.size positions == length fields = positions
    | otherwise = uncurry (assign fields) (foldl' step (candidates, positions) fields)
  where
    step (options, found) field = case Set.toList (options Map.! field) of
        [position] -> (Map.map (Set.delete position) options, Map.insert field position found)
        _ -> (options, found)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [rulesBlock, myBlock, nearbyBlock] = splitOn "\n\n" fileContent
        rules = map parseRule (lines rulesBlock)
        parseTicket line = map read (splitOn "," line) :: [Int]
        myTicket = parseTicket (lines myBlock !! 1)
        nearbyTickets = map parseTicket (tail (lines nearbyBlock))

        invalid ticket = [value | value <- ticket, not (any (fits value . snd) rules)]
        part1Res = sum (concatMap invalid nearbyTickets)
        validTickets = [ticket | ticket <- nearbyTickets, null (invalid ticket)]

        -- Part 2: each field starts with the positions where all the tickets fit...
        candidates = Map.fromList [(field, Set.fromList [position | position <- [0 .. length myTicket - 1], all (\ticket -> fits (ticket !! position) rule) validTickets]) | (field, rule) <- rules]
        -- ...and the fields that only have one take it from the rest
        positions = assign (map fst rules) candidates Map.empty
        part2Res = product [myTicket !! position | (field, position) <- Map.toList positions, "departure" `isPrefixOf` field]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
