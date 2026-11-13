import Data.Char (isSpace)
import Data.List (dropWhileEnd, foldl', intercalate)
import qualified Data.Map.Strict as M
import qualified Data.Set as S
import System.Environment (getArgs)

type Group = S.Set String
type Connections = M.Map String Group

-- Bron-Kerbosch builds every maximal group by extending the current one with
-- candidates connected to all its members. Picking a pivot avoids trying
-- candidates that would only lead to groups already found through the pivot.
bronKerbosch :: Connections -> Group -> Group -> Group -> [Group]
bronKerbosch connections group candidates excluded
    | S.null candidates && S.null excluded = [group]
    | otherwise = tryNodes (S.toList (candidates `S.difference` (connections M.! pivot))) candidates excluded
  where
    neighbours node = S.size (S.intersection (connections M.! node) candidates)
    pivot = snd (foldl' (\(most, chosen) node -> if neighbours node > most then (neighbours node, node) else (most, chosen)) (-1, "") (S.toList candidates ++ S.toList excluded))
    tryNodes [] _ _ = []
    tryNodes (node : rest) remaining done =
        bronKerbosch connections (S.insert node group) (S.intersection remaining linked) (S.intersection done linked)
            ++ tryNodes rest (S.delete node remaining) (S.insert node done)
      where
        linked = connections M.! node

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines . dropWhileEnd isSpace <$> readFile path

    let links = [(a, b) | line <- fileContent, let (a, _ : b) = break (== '-') line]
        connections = M.fromListWith S.union (concat [[(a, S.singleton b), (b, S.singleton a)] | (a, b) <- links])
        startsWithT computer = take 1 computer == "t"

        -- For every computer, any two of its neighbours that are also connected to
        -- each other form a triangle with it. Only looking at triangles in
        -- alphabetical order removes the duplicates found from each of the three corners.
        part1Res =
            length
                [ ()
                | (computer, neighbours) <- M.toList connections
                , a <- S.toList neighbours
                , b <- S.toList neighbours
                , computer < a && a < b && S.member b (connections M.! a)
                , any startsWithT [computer, a, b]
                ]

        -- Part 2: the LAN party is the largest group where everyone is connected to
        -- everyone else (the maximum clique)
        cliques = bronKerbosch connections S.empty (M.keysSet connections) S.empty
        lanParty = foldl' (\largest clique -> if S.size clique > S.size largest then clique else largest) S.empty cliques

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ intercalate "," (S.toAscList lanParty))
