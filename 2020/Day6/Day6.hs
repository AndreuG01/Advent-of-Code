import Data.Char (isSpace)
import Data.List (dropWhileEnd, isPrefixOf)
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

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let groups = [map Set.fromList (lines group) | group <- splitOn "\n\n" fileContent]
        part1Res = sum [Set.size (Set.unions people) | people <- groups]
        part2Res = sum [Set.size (foldr1 Set.intersection people) | people <- groups]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
