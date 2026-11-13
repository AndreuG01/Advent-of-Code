import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

-- Every bridge that can be built, as (length, strength)
bridges :: [(Int, Int)] -> Int -> IntSet.IntSet -> Int -> Int -> [(Int, Int)]
bridges components port used len strength =
    (len, strength)
        : concat
            [ bridges components (if port == a then b else a) (IntSet.insert i used) (len + 1) (strength + a + b)
            | (i, (a, b)) <- zip [0 ..] components
            , i `IntSet.notMember` used
            , port == a || port == b
            ]

parseComponent :: String -> (Int, Int)
parseComponent line = (read a, read b)
  where
    (a, _ : b) = break (== '/') line

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let built = bridges (map parseComponent (lines fileContent)) 0 IntSet.empty 0 0
        part1Res = maximum (map snd built)
        -- Tuples compare by length first, then strength
        part2Res = snd (maximum built)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
