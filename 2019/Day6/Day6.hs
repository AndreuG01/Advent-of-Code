import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

-- parents[x] = the object that x orbits
pathToCom :: Map String String -> String -> [String]
pathToCom parents name = case Map.lookup name parents of
    Nothing -> []
    Just parent -> parent : pathToCom parents parent

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let parents = Map.fromList [(satellite, center) | line <- lines fileContent, let [center, satellite] = splitOn ')' line]
        part1Res = sum [length (pathToCom parents name) | name <- Map.keys parents]

        -- The transfers go up to the first common object and back down
        part2Res
            | Map.member "YOU" parents && Map.member "SAN" parents =
                let you = Set.fromList (pathToCom parents "YOU")
                    santa = Set.fromList (pathToCom parents "SAN")
                    common = Set.intersection you santa
                 in Set.size (you Set.\\ common) + Set.size (santa Set.\\ common)
            | otherwise = 0

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show (part2Res :: Int))
