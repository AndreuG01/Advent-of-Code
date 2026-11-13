import Data.List (foldl')
import System.Environment (getArgs)

-- horizontal, vertical, horizontal with aim, vertical with aim, aim
type Position = (Int, Int, Int, Int, Int)

move :: Position -> String -> Position
move (horizontal, vertical, horizontal2, vertical2, aim) line =
    case direction of
        "forward" -> (horizontal + number, vertical, horizontal2 + number, vertical2 + number * aim, aim)
        "down" -> (horizontal, vertical + number, horizontal2, vertical2, aim + number)
        "up" -> (horizontal, vertical - number, horizontal2, vertical2, aim - number)
        _ -> (horizontal, vertical, horizontal2, vertical2, aim)
  where
    [direction, amount] = words line
    number = read amount

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let (horizontalCount, verticalCount, horizontalCount2, verticalCount2, _) =
            foldl' move (0, 0, 0, 0, 0) fileContent
        part1Res = horizontalCount * verticalCount
        part2Res = horizontalCount2 * verticalCount2

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
