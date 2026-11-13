import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl')
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Each letter halves the range, so the pass is just a binary number
-- and row * 8 + column is that same number
seatId :: String -> Int
seatId = foldl' (\res char -> res * 2 + (if char `elem` "BR" then 1 else 0)) 0

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let seats = Set.fromList (map seatId (lines fileContent))
        part1Res = Set.findMax seats
        part2Res = last (0 : [seat | seat <- [Set.findMin seats .. Set.findMax seats - 1], Set.notMember seat seats, Set.member (seat - 1) seats, Set.member (seat + 1) seats])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
