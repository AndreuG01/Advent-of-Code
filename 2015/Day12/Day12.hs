import Data.Char (isDigit, isSpace)
import System.Environment (getArgs)

-- Haskell's base has no JSON parser: a small one, objects keep only their values
data Json = JNumber Int | JString String | JArray [Json] | JObject [Json]

parseJson :: String -> (Json, String)
parseJson ('[' : rest) = let (items, rest') = parseItems ']' rest in (JArray items, rest')
parseJson ('{' : rest) = let (items, rest') = parseItems '}' rest in (JObject items, rest')
parseJson ('"' : rest) = let (string, rest') = break (== '"') rest in (JString string, drop 1 rest')
parseJson text@(char : _)
    | char == '-' || isDigit char = let (number, rest) = span (\c -> c == '-' || isDigit c) text in (JNumber (read number), rest)
parseJson text = error ("Invalid JSON: " ++ take 20 text)

parseItems :: Char -> String -> ([Json], String)
parseItems close (char : rest) | char == close = ([], rest)
parseItems close text = (item : items, rest')
  where
    (item, rest) = parseItem close text
    (items, rest') = parseItems close (dropWhile (== ',') rest)

-- Object members start with a key, which is skipped
parseItem :: Char -> String -> (Json, String)
parseItem '}' text = case parseJson text of
    (_, ':' : rest) -> parseJson rest
    _ -> error "Invalid JSON object"
parseItem _ text = parseJson text

-- Walk the JSON recursively and add up every number found
sumNumbers :: Bool -> Json -> Int
sumNumbers _ (JNumber number) = number
sumNumbers ignoreRed (JArray items) = sum (map (sumNumbers ignoreRed) items)
sumNumbers ignoreRed (JObject values)
    -- Part 2: skip any object (not array) that has "red" as a value
    | ignoreRed && any isRed values = 0
    | otherwise = sumNumbers ignoreRed (JArray values)
  where
    isRed (JString "red") = True
    isRed _ = False
sumNumbers _ (JString _) = 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . isSpace) <$> readFile path

    let (jsonObj, _) = parseJson fileContent

    putStrLn ("Part 1 res: " ++ show (sumNumbers False jsonObj))
    putStrLn ("Part 2 res: " ++ show (sumNumbers True jsonObj))
