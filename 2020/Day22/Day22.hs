import Data.Char (isSpace)
import Data.Foldable (toList)
import Data.List (dropWhileEnd, isPrefixOf)
import Data.Sequence (Seq, (|>))
import qualified Data.Sequence as Seq
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

score :: Seq Int -> Int
score deck = sum (zipWith (*) [Seq.length deck, Seq.length deck - 1 ..] (toList deck))

combat :: Seq Int -> Seq Int -> Seq Int
combat deck1 deck2
    | Seq.null deck1 = deck2
    | Seq.null deck2 = deck1
    | card1 > card2 = combat (rest1 |> card1 |> card2) rest2
    | otherwise = combat rest1 (rest2 |> card2 |> card1)
  where
    (card1, rest1) = (Seq.index deck1 0, Seq.drop 1 deck1)
    (card2, rest2) = (Seq.index deck2 0, Seq.drop 1 deck2)

-- Returns the winner and their deck
recursiveCombat :: Seq Int -> Seq Int -> (Int, Seq Int)
recursiveCombat = go Set.empty
  where
    go seen deck1 deck2
        | Seq.null deck1 = (2, deck2)
        | Seq.null deck2 = (1, deck1)
        | Set.member state seen = (1, deck1)
        | winner == 1 = go newSeen (rest1 |> card1 |> card2) rest2
        | otherwise = go newSeen rest1 (rest2 |> card2 |> card1)
      where
        state = (toList deck1, toList deck2)
        newSeen = Set.insert state seen
        (card1, rest1) = (Seq.index deck1 0, Seq.drop 1 deck1)
        (card2, rest2) = (Seq.index deck2 0, Seq.drop 1 deck2)
        winner
            | Seq.length rest1 >= card1 && Seq.length rest2 >= card2 = fst (recursiveCombat (Seq.take card1 rest1) (Seq.take card2 rest2))
            | card1 > card2 = 1
            | otherwise = 2 :: Int

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let [player1, player2] = [Seq.fromList (map read (tail (lines block))) | block <- splitOn "\n\n" fileContent]
        part1Res = score (combat player1 player2)
        part2Res = score (snd (recursiveCombat player1 player2))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
