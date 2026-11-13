import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf)
import qualified Data.IntMap as IntMap
import qualified Data.IntSet as IntSet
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

-- A rule is a letter, or a list of options, each a list of rule numbers
data Rule = Letter Char | Options [[Int]]

parseRule :: String -> (Int, Rule)
parseRule line
    | head body == '"' = (read number, Letter (body !! 1))
    | otherwise = (read number, Options [map read (words option) | option <- splitOn " | " body])
  where
    [number, body] = splitOn ": " line

-- Every position where the rule can end when it starts at pos
match :: IntMap.IntMap Rule -> Array Int Char -> Int -> Int -> IntSet.IntSet
match rules message rule pos
    | pos > snd (bounds message) = IntSet.empty
    | otherwise = case rules IntMap.! rule of
        Letter char -> if message ! pos == char then IntSet.singleton (pos + 1) else IntSet.empty
        Options options -> IntSet.unions [foldl' follow (IntSet.singleton pos) option | option <- options]
  where
    follow positions subRule = IntSet.unions [match rules message subRule start | start <- IntSet.toList positions]

countValid :: IntMap.IntMap Rule -> [String] -> Int
countValid rules messages = length (filter valid messages)
  where
    valid message = IntSet.member (length message) (match rules (listArray (0, length message - 1) message) 0 0)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [rulesBlock, messagesBlock] = splitOn "\n\n" fileContent
        rules = IntMap.fromList (map parseRule (lines rulesBlock))
        messages = lines messagesBlock

        part1Res = countValid rules messages

        -- Part 2: the loops are fine, because every rule uses at least one letter
        -- before going back to itself, so the matching always ends
        loopRules = IntMap.insert 8 (Options [[42], [42, 8]]) (IntMap.insert 11 (Options [[42, 31], [42, 11, 31]]) rules)
        part2Res = countValid loopRules messages

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
