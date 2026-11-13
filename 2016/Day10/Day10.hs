import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', isInfixOf, sort)
import qualified Data.Map.Strict as Map
import System.Environment (getArgs)

type Target = (String, Int)
type Chips = Map.Map Target [Int]

give :: Chips -> Target -> Int -> Chips
give chips target value = Map.insertWith (\new old -> old ++ new) target [value] chips

-- Only a bot holding two chips can act, and each bot does so exactly once
run :: Map.Map Int (Target, Target) -> [Int] -> Int -> Chips -> [Int] -> (Chips, Int)
run _ _ part1 chips [] = (chips, part1)
run rules wanted part1 chips (bot : ready) = run rules wanted newPart1 newChips newReady
  where
    [low, high] = sort (chips Map.! ("bot", bot))
    newPart1 = if [low, high] == wanted then bot else part1
    (lowTarget, highTarget) = rules Map.! bot
    (newChips, newReady) = foldl' pass (Map.insert ("bot", bot) [] chips, ready) [(lowTarget, low), (highTarget, high)]
    pass (current, waiting) (target@(kind, number), value) =
        let updated = give current target value
         in (updated, if kind == "bot" && length (updated Map.! target) == 2 then number : waiting else waiting)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    -- The chips part 1 asks about: the example uses other values
    let wanted = if "example" `isInfixOf` path then [2, 5] else [17, 61]
        instructions = map words (lines fileContent)
        -- e.g. "value 5 goes to bot 2"
        chips = foldl' (\current [_, value, _, _, _, bot] -> give current ("bot", read bot) (read value)) Map.empty [line | line <- instructions, head line == "value"]
        -- e.g. "bot 2 gives low to bot 1 and high to output 0"
        rules = Map.fromList [(read bot, ((lowKind, read low), (highKind, read high))) | [_, bot, _, _, _, lowKind, low, _, _, _, highKind, high] <- instructions]
        ready = [bot | (("bot", bot), held) <- Map.toList chips, length held == 2]
        (finalChips, part1Res) = run rules wanted 0 chips ready
        part2Res = product [head (finalChips Map.! ("output", output)) | output <- [0, 1, 2]]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
