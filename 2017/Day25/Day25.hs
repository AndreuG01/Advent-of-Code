import Control.Monad.ST (ST, runST)
import Data.Array (Array, listArray, (!))
import Data.Array.ST (STUArray, newArray, readArray, writeArray)
import Data.List (dropWhileEnd, elemIndex)
import Data.Maybe (fromJust)
import Data.Word (Word8)
import System.Environment (getArgs)

data Rule = Rule {write :: !Int, move :: !Int, nextState :: !Int}

lastWord :: String -> String
lastWord = last . words . dropWhileEnd (`elem` ".:")

chunks :: Int -> [a] -> [[a]]
chunks _ [] = []
chunks size values = take size values : chunks size (drop size values)

-- Returns how many 1s are on the tape at the end
runMachine :: Array Int (Rule, Rule) -> Int -> Int -> Int
runMachine rules start steps = runST $ do
    -- The cursor moves one slot a step, so it can't leave this tape
    tape <- newArray (-steps, steps) 0 :: ST s (STUArray s Int Word8)
    let go 0 _ _ !ones = return ones
        go left !state !cursor !ones = do
            value <- readArray tape cursor
            let rule = (if value == 0 then fst else snd) (rules ! state)
            writeArray tape cursor (fromIntegral (write rule))
            go (left - 1 :: Int) (nextState rule) (cursor + move rule) (ones + write rule - fromIntegral value)
    go steps start 0 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    -- Without the empty lines, each state takes exactly 9 lines
    let header1 : header2 : rest = filter (not . null) (lines fileContent)
        steps = read (reverse (words header2) !! 1)
        blocks = chunks 9 rest
        names = map (lastWord . head) blocks
        index name = fromJust (elemIndex name names)
        parseRule [writeLine, moveLine, nextLine] =
            Rule
                (read (lastWord writeLine))
                (if lastWord moveLine == "right" then 1 else -1)
                (index (lastWord nextLine))
        parseRule _ = error "bad rule"
        -- rules[state] = (rule for a 0, rule for a 1)
        rules =
            listArray
                (0, length blocks - 1)
                [(parseRule (take 3 (drop 2 block)), parseRule (take 3 (drop 6 block))) | block <- blocks]
        part1Res = runMachine rules (index (lastWord header1)) steps
        part2Res = 0 :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
