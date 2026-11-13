import Data.Char (isDigit)
import Data.List (foldl', sort)
import qualified Data.IntMap.Strict as IntMap
import System.Environment (getArgs)

data Monkey = Monkey {startItems :: [Int], operation :: [String], divisibleTest :: Int, trueDest :: Int, falseDest :: Int}

groupsOf7 :: [a] -> [[a]]
groupsOf7 [] = []
groupsOf7 xs = take 7 xs : groupsOf7 (drop 7 xs)

parseMonkey :: [String] -> Monkey
parseMonkey text =
    Monkey
        { startItems = map read (words (map (\c -> if isDigit c then c else ' ') (text !! 1)))
        , operation = words (drop 2 (dropWhile (/= '=') (text !! 2)))
        , divisibleTest = lastNumber (text !! 3)
        , trueDest = lastNumber (text !! 4)
        , falseDest = lastNumber (text !! 5)
        }
  where
    lastNumber = read . last . words

computeLevel :: Monkey -> Int -> Int
computeLevel monkey worryLevel = if op == "+" then one + two else one * two
  where
    [first, op, second] = operation monkey
    value word = if word == "old" then worryLevel else read word
    one = value first
    two = value second

computeMonkeys :: [Monkey] -> Bool -> Int
computeMonkeys monkeys partA = last inspected * last (init inspected)
  where
    numMonkeys = length monkeys
    monkeyMap = IntMap.fromList (zip [0 ..] monkeys)
    modulus = product (map divisibleTest monkeys)

    turn (items, counts) index =
        let monkey = monkeyMap IntMap.! index
            levels = map (adjust . computeLevel monkey) (items IntMap.! index)
            adjust level = if partA then level `div` 3 else level `mod` modulus
            destination level = if level `mod` divisibleTest monkey == 0 then trueDest monkey else falseDest monkey
            newItems = foldl' (\acc level -> IntMap.adjust (++ [level]) (destination level) acc) (IntMap.insert index [] items) levels
         in (newItems, IntMap.adjust (+ length levels) index counts)

    playRound state _ = foldl' turn state [0 .. numMonkeys - 1]
    start = (IntMap.fromList (zip [0 ..] (map startItems monkeys)), IntMap.fromList [(i, 0) | i <- [0 .. numMonkeys - 1]])
    rounds = if partA then 20 else 10000
    inspected = sort (IntMap.elems (snd (foldl' playRound start [1 .. rounds :: Int])))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let monkeys = map parseMonkey (groupsOf7 fileContent)
        part1Res = computeMonkeys monkeys True
        part2Res = computeMonkeys monkeys False

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
