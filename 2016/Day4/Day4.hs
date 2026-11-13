import Data.Char (chr, isSpace, ord)
import Data.List (dropWhileEnd, intercalate, isInfixOf, isPrefixOf, sortOn)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

checksum :: String -> String
checksum name = take 5 (map fst (sortOn order (Map.toList counts)))
  where
    counts = Map.fromListWith (+) [(letter, 1 :: Int) | letter <- name, letter /= '-']
    -- Most common letters first, ties in alphabetical order
    order (letter, count) = (negate count, letter)

decrypt :: String -> Int -> String
decrypt name sector = map shift name
  where
    shift '-' = ' '
    shift char = chr ((ord char - ord 'a' + sector) `mod` 26 + ord 'a')

-- e.g. "aaaaa-bbb-z-y-x-123[abxyz]" gives ("aaaaa-bbb-z-y-x", 123, "abxyz")
parseRoom :: String -> (String, Int, String)
parseRoom line = (name, read sector, takeWhile (/= ']') (drop 1 expected))
  where
    parts = splitOn "-" line
    name = intercalate "-" (init parts)
    (sector, expected) = break (== '[') (last parts)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let realRooms = [(name, sector) | (name, sector, expected) <- map parseRoom (lines fileContent), checksum name == expected]
        part1Res = sum (map snd realRooms)
        part2Res = last (0 : [sector | (name, sector) <- realRooms, "northpole" `isInfixOf` decrypt name sector])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: String -> String -> [String]
splitOn separator text = go [] text
  where
    go current rest
        | separator `isPrefixOf` rest = reverse current : go [] (drop (length separator) rest)
        | null rest = [reverse current]
        | otherwise = go (head rest : current) (tail rest)
