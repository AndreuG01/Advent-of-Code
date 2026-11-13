import Data.Char (isDigit)
import System.Environment (getArgs)

-- Every number in the text, with its sign
numbers :: String -> [Int]
numbers [] = []
numbers text@(char : rest)
    | isDigit char || (char == '-' && not (null rest) && isDigit (head rest)) =
        let (number, after) = span isDigit (if char == '-' then rest else text)
         in (if char == '-' then negate else id) (read number) : numbers after
    | otherwise = numbers rest

-- The highest y reached, or -1 if the probe never stops inside the target
launch :: [Int] -> Int -> Int -> Int
launch [left, right, bottom, top] = go 0 0 0
  where
    go x y highest velocityX velocityY
        | x > right || y < bottom = -1
        | left <= newX && newX <= right && bottom <= newY && newY <= top = newHighest
        | otherwise = go newX newY newHighest (max (velocityX - 1) 0) (velocityY - 1)
      where
        newX = x + velocityX
        newY = y + velocityY
        newHighest = max highest newY
launch _ = \_ _ -> -1

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    -- "target area: x=20..30, y=-10..-5"
    let target = numbers (head fileContent)
        right = target !! 1
        bottom = target !! 2
        -- Going up, the probe comes back to y = 0 with the same speed, so a bigger velocityY overshoots
        highests = [highest | velocityX <- [1 .. right], velocityY <- [bottom .. negate bottom], let highest = launch target velocityX velocityY, highest /= -1]
        part1Res = maximum (0 : highests)
        part2Res = length highests

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
