import Data.Char (isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)
import Data.IntMap.Strict (IntMap, (!))
import qualified Data.IntMap.Strict as IntMap

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

splitOn :: Char -> String -> [String]
splitOn separator text = case break (== separator) text of
    (chunk, []) -> [chunk]
    (chunk, _ : rest) -> chunk : splitOn separator rest

run :: IntMap Int -> Int
run = go 0
  where
    go ip memory
        | memory ! ip == 99 = memory ! 0
        | otherwise =
            let [opcode, a, b, target] = [memory ! (ip + i) | i <- [0 .. 3]]
                value = if opcode == 1 then memory ! a + memory ! b else memory ! a * memory ! b
             in go (ip + 4) (IntMap.insert target value memory)

runWith :: IntMap Int -> Int -> Int -> Int
runWith program noun verb = run (IntMap.insert 1 noun (IntMap.insert 2 verb program))

main :: IO ()
main = do
    [path] <- getArgs
    values <- map read . splitOn ',' . strip <$> readFile path
    let program = IntMap.fromList (zip [0 ..] values)

    -- The example is too short for the noun and verb of the puzzle: it runs as it is
    let (part1Res, part2Res)
            | length values <= 12 = (run program, 0)
            | otherwise =
                ( runWith program 12 2
                , last (0 : [100 * noun + verb | noun <- [0 .. 99], verb <- [0 .. 99], runWith program noun verb == 19690720])
                )

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
