import Data.List (intercalate, isInfixOf, transpose)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Rules = Map.Map String [String]

rotate :: [String] -> [String]
rotate = transpose . reverse

variants :: [String] -> [[String]]
variants pattern = concat [[rotated, reverse rotated] | rotated <- take 4 (tail (iterate rotate pattern))]

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn separator rest

-- Store every rotation and flip of each rule, so a lookup is enough
parseRules :: String -> Rules
parseRules fileContent =
    Map.fromList
        [ (intercalate "/" variant, splitOn '/' result)
        | [source, "=>", result] <- map words (lines fileContent)
        , variant <- variants (splitOn '/' source)
        ]

chunks :: Int -> [a] -> [[a]]
chunks _ [] = []
chunks size values = take size values : chunks size (drop size values)

enhance :: Rules -> [String] -> [String]
enhance rules grid = concatMap enhanceBand (chunks block grid)
  where
    block = if even (length grid) then 2 else 3
    -- A band is block rows: cut it into squares and join their new squares side by side
    enhanceBand band =
        map concat (transpose [rules Map.! intercalate "/" square | square <- transpose (map (chunks block) band)])

pixelsOn :: [String] -> Int
pixelsOn grid = length (filter (== '#') (concat grid))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    -- The example only has rules for two enhancements
    let example = "example" `isInfixOf` path
        part1Iterations = if example then 2 else 5
        part2Iterations = if example then 2 else 18
        grids = iterate (enhance (parseRules fileContent)) [".#.", "..#", "###"]

    putStrLn ("Part 1 res: " ++ show (pixelsOn (grids !! part1Iterations)))
    putStrLn ("Part 2 res: " ++ show (pixelsOn (grids !! part2Iterations)))
