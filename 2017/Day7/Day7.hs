import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

data Program = Program {name :: String, weight :: Int, above :: [String]}

-- e.g. "fwft (72) -> ktlj, cntj, xhth"
parseProgram :: String -> Program
parseProgram line = Program first (read (filter (`notElem` "()") second)) (drop 1 rest)
  where
    first : second : rest = words (filter (/= ',') line)

towerWeight :: Map.Map String Program -> String -> Int
towerWeight programs program =
    weight (programs Map.! program) + sum (map (towerWeight programs) (above (programs Map.! program)))

fixedWeight :: Map.Map String Program -> String -> Int -> Int
fixedWeight programs program target = case oddOnes of
    (child, tower) : _ -> fixedWeight programs child (head (filter (/= tower) towers))
    -- The disc above is balanced, so this program is the wrong one
    [] -> weight (programs Map.! program) + target - towerWeight programs program
  where
    children = above (programs Map.! program)
    towers = map (towerWeight programs) children
    -- The odd tower out is the only one with a weight nobody else has
    oddOnes =
        [ (child, tower)
        | (child, tower) <- zip children towers
        , length (filter (== tower) towers) == 1
        , length towers > 2
        ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let parsed = map parseProgram (lines fileContent)
        programs = Map.fromList [(name program, program) | program <- parsed]
        -- The bottom program is the only one nobody holds
        held = Set.fromList (concatMap above parsed)
        part1Res = head [name program | program <- parsed, name program `Set.notMember` held]
        part2Res = fixedWeight programs part1Res (towerWeight programs part1Res)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
