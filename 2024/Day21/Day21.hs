import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.Map.Strict as M
import System.Environment (getArgs)

-- Every button by rows; ' ' marks the gap the arms must never point at
type Keypad = [String]

numericKeypad :: Keypad
numericKeypad = ["789", "456", "123", " 0A"]

directionalKeypad :: Keypad
directionalKeypad = [" ^A", "<v>"]

position :: Keypad -> Char -> (Int, Int)
position keypad key = case [(row, col) | (row, buttons) <- zip [0 ..] keypad, (col, button) <- zip [0 ..] buttons, button == key] of
    found : _ -> found
    [] -> error ("No button " ++ [key])

candidateMoves :: Keypad -> Char -> Char -> [String]
candidateMoves keypad start end =
    -- Changing direction as few times as possible is always best, so only try
    -- all horizontal moves then all vertical ones, or the other way round,
    -- skipping whichever order would sweep the arm over the gap
    [horizontal ++ vertical ++ "A" | (r1, c2) /= gap] ++ [vertical ++ horizontal ++ "A" | (r2, c1) /= gap]
  where
    (r1, c1) = position keypad start
    (r2, c2) = position keypad end
    horizontal = replicate (abs (c2 - c1)) (if c2 > c1 then '>' else '<')
    vertical = replicate (abs (r2 - r1)) (if r2 > r1 then 'v' else '^')
    gap = position keypad ' '

maxRobots :: Int
maxRobots = 26

-- Every arm starts on A and goes back to A after each press it makes, so each
-- move between two buttons can be solved on its own. pairCosts ! robots holds,
-- for every move on a directional keypad, the fewest presses on my own keypad
-- needed for the robot `robots` levels away to make it and press.
pairCosts :: Array Int (M.Map (Char, Char) Int)
pairCosts = listArray (1, maxRobots) [table robots | robots <- [1 .. maxRobots]]
  where
    keys = " ^A<v>"
    table robots = M.fromList [((a, b), best directionalKeypad (robots - 1) a b) | a <- keys, b <- keys, a /= ' ', b /= ' ']

-- Fewest presses on my own keypad for the robot `robots` levels away to type the sequence
presses :: Int -> String -> Int
presses 0 sequence = length sequence
presses robots sequence = sum [pairCosts ! robots M.! move | move <- zip ('A' : sequence) sequence]

best :: Keypad -> Int -> Char -> Char -> Int
best keypad robots start end = minimum [presses robots moves | moves <- candidateMoves keypad start end]

totalComplexity :: [String] -> Int -> Int
totalComplexity codes robots = sum [complexity code | code <- codes]
  where
    complexity code = sum [best numericKeypad (robots - 1) a b | (a, b) <- zip ('A' : code) code] * read (takeWhile (/= 'A') code)

main :: IO ()
main = do
    [path] <- getArgs
    codes <- lines . dropWhileEnd isSpace <$> readFile path

    -- The robot at the door plus the two robots on directional keypads
    putStrLn ("Part 1 res: " ++ show (totalComplexity codes 3))
    -- Part 2: the robot at the door plus 25 robots on directional keypads
    putStrLn ("Part 2 res: " ++ show (totalComplexity codes 26))
