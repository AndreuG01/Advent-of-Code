import Data.Array.Unboxed
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every run of digits in the text
naturals :: String -> [Int]
naturals [] = []
naturals text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : naturals after
    | otherwise = naturals rest

squares :: [Int] -> [(Int, Int)]
squares [_, left, top, width, height] = [(x, y) | x <- [left .. left + width - 1], y <- [top .. top + height - 1]]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- e.g. "#123 @ 3,2: 5x4" -> [123, 3, 2, 5, 4]
    let claims = map naturals (lines fileContent)
        maxX = maximum [left + width | [_, left, _, width, _] <- claims]
        maxY = maximum [top + height | [_, _, top, _, height] <- claims]
        fabric = accumArray (+) 0 ((0, 0), (maxX, maxY)) [(square, 1) | claim <- claims, square <- squares claim] :: UArray (Int, Int) Int

        part1Res = length (filter (>= 2) (elems fabric))
        alone = [claimId | claim@(claimId : _) <- claims, all (\square -> fabric ! square == 1) (squares claim)]
        part2Res = if null alone then 0 else last alone

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
