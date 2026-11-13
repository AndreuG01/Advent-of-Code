import qualified Data.IntMap.Strict as IntMap
import qualified Data.IntSet as IntSet
import System.Environment (getArgs)

type Pipes = IntMap.IntMap [Int]

-- e.g. "2 <-> 0, 3, 4"
parseLine :: String -> (Int, [Int])
parseLine line = (read program, map read others)
  where
    program : _ : others = words (filter (/= ',') line)

findGroup :: Pipes -> Int -> IntSet.IntSet
findGroup pipes start = search (IntSet.singleton start) [start]
  where
    search group [] = group
    search group (current : pending) =
        let new = IntSet.fromList (pipes IntMap.! current) `IntSet.difference` group
         in search (IntSet.union group new) (IntSet.toList new ++ pending)

countGroups :: Pipes -> IntSet.IntSet -> Int
countGroups pipes pending
    | IntSet.null pending = 0
    | otherwise = 1 + countGroups pipes (pending `IntSet.difference` findGroup pipes (IntSet.findMin pending))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let pipes = IntMap.fromList (map parseLine (lines fileContent))
        part1Res = IntSet.size (findGroup pipes 0)
        part2Res = countGroups pipes (IntMap.keysSet pipes)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
