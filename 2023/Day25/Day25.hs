import qualified Data.Map.Strict as Map
import qualified Data.Sequence as Seq
import qualified Data.Set as Set
import System.Environment (getArgs)

type Graph = Map.Map String (Set.Set String)

type Used = Set.Set (String, String)

-- Shortest path that respects the wires already used in that direction
findPath :: Graph -> String -> String -> Used -> Map.Map String (Maybe String)
findPath graph source target used = go (Seq.singleton source) (Map.singleton source Nothing)
  where
    go queue previous = case Seq.viewl queue of
        Seq.EmptyL -> previous
        curr Seq.:< rest
            | curr == target -> previous
            | otherwise ->
                let next = [neighbour | neighbour <- Set.toList (graph Map.! curr), not (Map.member neighbour previous), not (Set.member (curr, neighbour) used)]
                 in go (foldl (Seq.|>) rest next) (foldl (\current neighbour -> Map.insert neighbour (Just curr) current) previous next)

-- Sends one unit of flow along the path found, going back cancels the flow
addPath :: Map.Map String (Maybe String) -> String -> Used -> Used
addPath previous curr used = case previous Map.! curr of
    Nothing -> used
    Just before
        | Set.member (curr, before) used -> addPath previous before (Set.delete (curr, before) used)
        | otherwise -> addPath previous before (Set.insert (before, curr) used)

-- Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
-- are on different sides of the cut, and the last search can only see the group
-- of the source
groupSize :: Graph -> String -> String -> Maybe Int
groupSize graph source target = if Map.member target reached then Nothing else Just (Map.size reached)
  where
    used = iterate (\current -> addPath (findPath graph source target current) target current) Set.empty !! 3
    reached = findPath graph source target used

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let graph = Map.fromListWith Set.union [wire | line <- fileContent, let (name, _ : others) = break (== ':') line, other <- words others, wire <- [(name, Set.singleton other), (other, Set.singleton name)]]
        names = Map.keys graph

        part1Res = head [size * (length names - size) | target <- tail names, Just size <- [groupSize graph (head names) target]]
        part2Res = 0 :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
