import Data.Array
import Data.Bits (setBit, testBit)
import Data.Foldable (toList)
import Data.List (foldl')
import qualified Data.Map.Strict as Map
import qualified Data.Sequence as Seq
import System.Environment (getArgs)

wide, profileRows :: Int
wide = 7
profileRows = 32

-- Each rock as its cells, from its bottom left corner
rocks :: Array Int [(Int, Int)]
rocks =
    listArray
        (0, 4)
        [ [(0, 0), (1, 0), (2, 0), (3, 0)]
        , [(1, 0), (0, 1), (1, 1), (2, 1), (1, 2)]
        , [(0, 0), (1, 0), (2, 0), (2, 1), (2, 2)]
        , [(0, 0), (0, 1), (0, 2), (0, 3)]
        , [(0, 0), (1, 0), (0, 1), (1, 1)]
        ]

-- Every row of the chamber is a bitmask of its cells
type Chamber = Seq.Seq Int

fits :: [(Int, Int)] -> Int -> Int -> Chamber -> Bool
fits rock x y chamber = all free rock
  where
    free (cellX, cellY) =
        let cx = cellX + x
            cy = cellY + y
         in cx >= 0 && cx < wide && cy >= 0 && (cy >= Seq.length chamber || not (testBit (Seq.index chamber cy) cx))

place :: [(Int, Int)] -> Int -> Int -> Chamber -> Chamber
place rock x y chamber = foldl' addCell chamber rock
  where
    addCell ch (cellX, cellY) =
        let cy = y + cellY
            grown = ch Seq.>< Seq.replicate (max 0 (cy + 1 - Seq.length ch)) 0
         in Seq.adjust' (`setBit` (x + cellX)) cy grown

towerHeight :: Array Int Char -> Int -> Int
towerHeight jets totalRocks = go 0 0 0 Seq.empty Map.empty
  where
    numJets = rangeSize (bounds jets)

    go rockNum jet skippedHeight chamber seen
        | rockNum >= totalRocks = Seq.length chamber + skippedHeight
        | otherwise =
            let rock = rocks ! (rockNum `mod` 5)
                (x, y, jet') = fall rock 2 (Seq.length chamber + 3) jet
                chamber' = place rock x y chamber
                rockNum' = rockNum + 1
                height = Seq.length chamber'
             in -- Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
                if skippedHeight == 0 && height >= profileRows
                    then
                        let key = (rockNum' `mod` 5, jet', toList (Seq.drop (height - profileRows) chamber'))
                         in case Map.lookup key seen of
                                Just (seenRocks, seenHeight) ->
                                    let cycleRocks = rockNum' - seenRocks
                                        cycleHeight = height - seenHeight
                                        cycles = (totalRocks - rockNum') `div` cycleRocks
                                     in go (rockNum' + cycles * cycleRocks) jet' (cycles * cycleHeight) chamber' seen
                                Nothing -> go rockNum' jet' 0 chamber' (Map.insert key (rockNum', height) seen)
                    else go rockNum' jet' skippedHeight chamber' seen
      where
        fall rock x y j =
            let push = if jets ! j == '>' then 1 else -1
                nextJet = (j + 1) `mod` numJets
                x' = if fits rock (x + push) y chamber then x + push else x
             in if fits rock x' (y - 1) chamber then fall rock x' (y - 1) nextJet else (x', y, nextJet)

main :: IO ()
main = do
    [path] <- getArgs
    text <- filter (`elem` "<>") <$> readFile path

    let jets = listArray (0, length text - 1) text
        part1Res = towerHeight jets 2022
        part2Res = towerHeight jets 1000000000000

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
