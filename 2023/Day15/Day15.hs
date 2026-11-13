import Data.Char (ord)
import Data.List (foldl')
import qualified Data.IntMap.Strict as IntMap
import System.Environment (getArgs)

getHash :: String -> Int
getHash = foldl' (\res character -> (res + ord character) * 17 `mod` 256) 0

splitOn :: Char -> String -> [String]
splitOn sep text = case break (== sep) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOn sep rest

part1 :: [String] -> Int
part1 = sum . map getHash

-- Every box keeps its lenses in order, as (label, focal length)
part2 :: [String] -> Int
part2 input = sum [(key + 1) * pos * focalLength | (key, lenses) <- IntMap.toList boxes, (pos, (_, focalLength)) <- zip [1 ..] lenses]
  where
    boxes = foldl' step IntMap.empty input
    step currBoxes text = case break (`elem` "=-") text of
        (boxStr, '=' : focalLengthText) ->
            let focalLength = read focalLengthText
                setLens lenses
                    | boxStr `elem` map fst lenses = [(label, if label == boxStr then focalLength else old) | (label, old) <- lenses]
                    | otherwise = lenses ++ [(boxStr, focalLength)]
             in IntMap.alter (Just . setLens . concat) (getHash boxStr) currBoxes
        (boxStr, _) -> IntMap.adjust (filter ((/= boxStr) . fst)) (getHash boxStr) currBoxes

main :: IO ()
main = do
    [path] <- getArgs
    strings <- splitOn ',' . filter (/= '\n') <$> readFile path

    putStrLn ("Part 1 res: " ++ show (part1 strings))
    putStrLn ("Part 2 res: " ++ show (part2 strings))
