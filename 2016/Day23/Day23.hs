import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

-- "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
isMultiplyLoop :: (Int -> Maybe [String]) -> Int -> Bool
isMultiplyLoop instructionAt i = case mapM instructionAt [i .. i + 5] of
    Just [["cpy", _, copied], ["inc", _], ["dec", inner], ["jnz", innerJump, "-2"], ["dec", outer], ["jnz", outerJump, "-5"]] ->
        copied == inner && inner == innerJump && outer == outerJump
    _ -> False

toggle :: [String] -> [String]
toggle [name, x] = [if name == "inc" then "dec" else "inc", x]
toggle (name : rest) = (if name == "jnz" then "cpy" else "jnz") : rest
toggle [] = []

run :: [[String]] -> Int -> Int
run instructions a = go 0 (IntMap.fromList (zip [0 ..] instructions)) (Map.fromList [("a", a), ("b", 0), ("c", 0), ("d", 0)])
  where
    -- tgl changes the program, so it travels with the registers
    go i program registers = case instructionAt i of
        Nothing -> registers Map.! "a"
        Just instruction
            | isMultiplyLoop instructionAt i ->
                let ["cpy", source, inner] = instruction
                    target = program IntMap.! (i + 1) !! 1
                    outer = program IntMap.! (i + 4) !! 1
                    added = registers Map.! target + value registers source * registers Map.! outer
                 in go (i + 6) program (Map.insert outer 0 (Map.insert inner 0 (Map.insert target added registers)))
            | isAddLoop instructionAt i ->
                let target = instruction !! 1
                    counter = program IntMap.! (i + 1) !! 1
                 in go (i + 3) program (Map.insert counter 0 (Map.insert target (registers Map.! target + registers Map.! counter) registers))
            | otherwise -> case instruction of
                -- A toggled instruction can be invalid
                ["cpy", x, y] -> go (i + 1) program (if Map.member y registers then Map.insert y (value registers x) registers else registers)
                ["inc", x] -> go (i + 1) program (Map.adjust (+ 1) x registers)
                ["dec", x] -> go (i + 1) program (Map.adjust (subtract 1) x registers)
                ["jnz", x, y] | value registers x /= 0 -> go (i + value registers y) program registers
                ["tgl", x] -> go (i + 1) (IntMap.adjust toggle (i + value registers x) program) registers
                _ -> go (i + 1) program registers
      where
        instructionAt j = IntMap.lookup j program

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let instructions = map words (lines fileContent)
        part1Res = run instructions 7
        part2Res = run instructions 12

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

type Registers = Map.Map String Int

value :: Registers -> String -> Int
value registers operand = Map.findWithDefault (read operand) operand registers

-- "inc x, dec y, jnz y -2" adds y to x one by one
isAddLoop :: (Int -> Maybe [String]) -> Int -> Bool
isAddLoop instructionAt i = case (instructionAt i, instructionAt (i + 1), instructionAt (i + 2)) of
    (Just ("inc" : _), Just ["dec", counter], Just ["jnz", jumpCounter, "-2"]) -> jumpCounter == counter
    _ -> False
