import Data.Array.Unboxed
import System.Environment (getArgs)

type SeaFloor = UArray (Int, Int) Char

-- Moves everybody of one herd at once, and says if anybody moved
moveHerd :: Char -> (Int, Int) -> SeaFloor -> (SeaFloor, Bool)
moveHerd herd (rowStep, columnStep) seaFloor = (seaFloor // concat [[(from, '.'), (to, herd)] | (from, to) <- moves], not (null moves))
  where
    (_, (lastRow, lastColumn)) = bounds seaFloor
    moves =
        [ ((i, j), next)
        | ((i, j), cell) <- assocs seaFloor
        , cell == herd
        , let next = ((i + rowStep) `mod` (lastRow + 1), (j + columnStep) `mod` (lastColumn + 1))
        , seaFloor ! next == '.'
        ]

stepsUntilStill :: SeaFloor -> Int
stepsUntilStill seaFloor
    | not movedEast && not movedSouth = 1
    | otherwise = 1 + stepsUntilStill afterSouth
  where
    (afterEast, movedEast) = moveHerd '>' (0, 1) seaFloor
    (afterSouth, movedSouth) = moveHerd 'v' (1, 0) afterEast

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let seaFloor = listArray ((0, 0), (length fileContent - 1, length (head fileContent) - 1)) (concat fileContent)
        part1Res = stepsUntilStill seaFloor
        part2Res = 0 :: Int -- Day 25 has no puzzle for part 2

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
