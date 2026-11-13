import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

move :: Char -> (Int, Int)
move 'U' = (-1, 0)
move 'D' = (1, 0)
move 'L' = (0, -1)
move _ = (0, 1)

squareKeypad :: [String]
squareKeypad =
    [ "123"
    , "456"
    , "789"
    ]

diamondKeypad :: [String]
diamondKeypad =
    [ "  1  "
    , " 234 "
    , "56789"
    , " ABC "
    , "  D  "
    ]

isKey :: [String] -> (Int, Int) -> Bool
isKey keypad (row, col) = row >= 0 && row < length keypad && col >= 0 && col < length (keypad !! row) && keypad !! row !! col /= ' '

bathroomCode :: [String] -> [String] -> String
bathroomCode keypad instructions = map (\(row, col) -> keypad !! row !! col) (tail (scanl followLine start instructions))
  where
    -- Both keypads start on the 5
    start = head [(row, col) | (row, line) <- zip [0 ..] keypad, (col, key) <- zip [0 ..] line, key == '5']
    followLine = foldl step
    step (row, col) direction =
        let (dRow, dCol) = move direction
            new = (row + dRow, col + dCol)
         in if isKey keypad new then new else (row, col) -- moves off the keypad are ignored

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let part1Res = bathroomCode squareKeypad (lines fileContent)
        part2Res = bathroomCode diamondKeypad (lines fileContent)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
