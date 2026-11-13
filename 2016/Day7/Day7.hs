import Data.Char (isSpace)
import Data.List (dropWhileEnd, isInfixOf, tails)
import System.Environment (getArgs)

hasAbba :: String -> Bool
hasAbba text = or [a == d && b == c && a /= b | (a : b : c : d : _) <- tails text]

supportsTls :: [String] -> [String] -> Bool
supportsTls supernets hypernets = any hasAbba supernets && not (any hasAbba hypernets)

supportsSsl :: [String] -> [String] -> Bool
supportsSsl supernets hypernets =
    or [any ([b, a, b] `isInfixOf`) hypernets | part <- supernets, (a : b : c : _) <- tails part, a == c, a /= b]

-- Splitting on the brackets leaves the hypernet sequences at the odd positions
splitBrackets :: String -> [String]
splitBrackets text = case break (`elem` "[]") text of
    (part, _ : rest) -> part : splitBrackets rest
    (part, []) -> [part]

everyOther :: [a] -> [a]
everyOther (x : _ : rest) = x : everyOther rest
everyOther rest = rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let addresses = [(everyOther parts, everyOther (drop 1 parts)) | parts <- map splitBrackets (lines fileContent)]
        part1Res = length (filter (uncurry supportsTls) addresses)
        part2Res = length (filter (uncurry supportsSsl) addresses)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
