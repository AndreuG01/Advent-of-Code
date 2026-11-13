import qualified Data.Sequence as Seq
import qualified Data.Set as Set
import System.Environment (getArgs)

type Cube = (Int, Int, Int)

neighbors :: Cube -> [Cube]
neighbors (x, y, z) = [(x + 1, y, z), (x - 1, y, z), (x, y + 1, z), (x, y - 1, z), (x, y, z + 1), (x, y, z - 1)]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let cubes = Set.fromList [read ("(" ++ line ++ ")") | line <- fileContent] :: Set.Set Cube
        part1Res = length [() | cube <- Set.toList cubes, side <- neighbors cube, not (Set.member side cubes)]

        -- Part 2: flood the air from outside the droplet, counting each time the water touches lava
        values = concat [[x, y, z] | (x, y, z) <- Set.toList cubes]
        lowest = minimum values - 1
        highest = maximum values + 1
        inside (x, y, z) = all (\v -> v >= lowest && v <= highest) [x, y, z]
        start = (lowest, lowest, lowest)
        flood pending water touched = case Seq.viewl pending of
            Seq.EmptyL -> touched
            curr Seq.:< rest ->
                let sides = filter inside (neighbors curr)
                    lava = length (filter (`Set.member` cubes) sides)
                    new = Set.toList (Set.fromList [side | side <- sides, not (Set.member side cubes), not (Set.member side water)])
                 in flood (rest Seq.>< Seq.fromList new) (foldr Set.insert water new) (touched + lava)
        part2Res = flood (Seq.singleton start) (Set.singleton start) 0 :: Int

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
