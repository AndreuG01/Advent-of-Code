import Data.Char (isSpace)
import Data.List (dropWhileEnd, transpose)
import System.Environment (getArgs)

-- The schematics are separated by empty lines
schematics :: [String] -> [[String]]
schematics [] = []
schematics content = schematic : schematics (drop 1 rest)
  where
    (schematic, rest) = break null content

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let allSchematics = schematics fileContent
        -- Height of each column, not counting the full row at the top (locks) or
        -- at the bottom (keys)
        heights schematic = [length (filter (== '#') column) - 1 | column <- transpose schematic]
        isLock schematic = take 1 (concat schematic) == "#"
        locks = [heights schematic | schematic <- allSchematics, isLock schematic]
        keys = [heights schematic | schematic <- allSchematics, not (isLock schematic)]
        -- The space a pin and a key can share is everything between the top and bottom rows
        space = length (last allSchematics) - 2

        part1Res = length [() | lock <- locks, key <- keys, and (zipWith (\pin cut -> pin + cut <= space) lock key)]

    putStrLn ("Part 1 res: " ++ show part1Res)
