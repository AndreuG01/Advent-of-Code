import Data.Bits ((.&.), (.|.))
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every run of digits in the text
naturals :: String -> [Int]
naturals [] = []
naturals text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : naturals after
    | otherwise = naturals rest

splitOn :: String -> String -> [String]
splitOn separator = go ""
  where
    go current [] = [reverse current]
    go current text@(c : rest)
        | separator `isPrefixOf` text = reverse current : go "" (drop (length separator) text)
        | otherwise = go (c : current) rest

fromBool :: Bool -> Int
fromBool b = if b then 1 else 0

operations :: Map.Map String ([Int] -> Int -> Int -> Int)
operations =
    Map.fromList
        [ ("addr", \r a b -> r !! a + r !! b)
        , ("addi", \r a b -> r !! a + b)
        , ("mulr", \r a b -> r !! a * r !! b)
        , ("muli", \r a b -> r !! a * b)
        , ("banr", \r a b -> r !! a .&. r !! b)
        , ("bani", \r a b -> r !! a .&. b)
        , ("borr", \r a b -> r !! a .|. r !! b)
        , ("bori", \r a b -> r !! a .|. b)
        , ("setr", \r a _ -> r !! a)
        , ("seti", \_ a _ -> a)
        , ("gtir", \r a b -> fromBool (a > r !! b))
        , ("gtri", \r a b -> fromBool (r !! a > b))
        , ("gtrr", \r a b -> fromBool (r !! a > r !! b))
        , ("eqir", \r a b -> fromBool (a == r !! b))
        , ("eqri", \r a b -> fromBool (r !! a == b))
        , ("eqrr", \r a b -> fromBool (r !! a == r !! b))
        ]

run :: String -> [Int] -> Int -> Int -> Int -> [Int]
run operation registers a b c = [if i == c then value else r | (i, r) <- zip [0 ..] registers]
  where
    value = (operations Map.! operation) registers a b

-- An opcode with a single option takes that option away from the others
resolve :: Map.Map Int (Set.Set String) -> Map.Map Int String
resolve possible = case [(opcode, name) | (opcode, names) <- Map.toList possible, [name] <- [Set.toList names]] of
    [] -> Map.empty
    ((opcode, name) : _) -> Map.insert opcode name (resolve (Map.map (Set.delete name) (Map.delete opcode possible)))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The samples and the test program are separated by a few empty lines
    let parts = splitOn "\n\n\n\n" fileContent
        samples = splitOn "\n\n" (parts !! 0)
        program = if length parts > 1 then lines (parts !! 1) else []

        matchingFor sample =
            let numbers = naturals sample
                (before, [opcode, a, b, c], after) = (take 4 numbers, take 4 (drop 4 numbers), drop 8 numbers)
             in (opcode, Set.fromList [name | name <- Map.keys operations, run name before a b c == after])
        results = map matchingFor samples
        part1Res = length [() | (_, matching) <- results, Set.size matching >= 3]

        -- possible[opcode] = the operations that fit every sample seen with that opcode
        possible = foldl' (\m (opcode, matching) -> Map.insertWith Set.intersection opcode matching m) Map.empty results
        opcodes = resolve possible

        execute registers line =
            let [opcode, a, b, c] = map read (words line)
             in run (opcodes Map.! opcode) registers a b c
        part2Res = foldl' execute [0, 0, 0, 0] program !! 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
