import qualified Data.Set as Set
import System.Environment (getArgs)

type Point = (Int, Int)

move :: Point -> Char -> Point
move (x, y) '^' = (x, y + 1)
move (x, y) '>' = (x + 1, y)
move (x, y) '<' = (x - 1, y)
move (x, y) _ = (x, y - 1)

visited :: String -> Set.Set Point
visited = Set.fromList . scanl move (0, 0)

-- Every other move, starting with the first or the second
everyOther :: String -> String
everyOther (a : _ : rest) = a : everyOther rest
everyOther rest = rest

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (`elem` "^>v<()") <$> readFile path

    let part1Res = Set.size (visited fileContent)
        -- Santa and Robo-Santa take turns
        santa = visited (everyOther fileContent)
        roboSanta = visited (everyOther (drop 1 fileContent))
        part2Res = Set.size (Set.union santa roboSanta)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
