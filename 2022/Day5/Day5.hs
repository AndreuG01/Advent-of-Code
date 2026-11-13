import Data.List (foldl')
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- Not using a stack since the input comes in reverse order: position 0 is the top
type Stacks = Map.Map Int String

data State = State {fillDone :: Bool, stacksPart1 :: Stacks, stacksPart2 :: Stacks}

fillChar :: State -> (Int, Char) -> State
fillChar state (idx, char)
    | done || char `elem` " []" = state {fillDone = done}
    | otherwise = State done (Map.adjust (++ [char]) (idx `div` 4) (stacksPart1 state)) (Map.adjust (++ [char]) (idx `div` 4) (stacksPart2 state))
  where
    done = fillDone state || char == '1'

moveCrates :: Int -> Int -> Int -> Bool -> Stacks -> Stacks
moveCrates how origin to oneByOne stacks = Map.insert origin rest (Map.adjust (moved ++) to stacks)
  where
    (taken, rest) = splitAt how (stacks Map.! origin)
    moved = if oneByOne then reverse taken else taken

step :: State -> String -> State
step state line = case words line of
    ["move", how, "from", origin, "to", to] ->
        let (h, o, t) = (read how, read origin - 1, read to - 1)
         in state {stacksPart1 = moveCrates h o t True (stacksPart1 state), stacksPart2 = moveCrates h o t False (stacksPart2 state)}
    _ -> foldl' fillChar state (zip [1 ..] line)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let empty = Map.fromList [(i, "") | i <- [0 .. 9]]
        final = foldl' step (State False empty empty) fileContent
        tops stacks = [head stack | stack <- Map.elems stacks, not (null stack)]
        part1Res = tops (stacksPart1 final)
        part2Res = tops (stacksPart2 final)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
