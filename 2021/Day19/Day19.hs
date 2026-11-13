import Data.List (isPrefixOf)
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

type Point = (Int, Int, Int)

-- (axis for x, axis for y, axis for z, sign for x, sign for y, sign for z)
type Rotation = (Int, Int, Int, Int, Int, Int)

readScanners :: [String] -> [[Point]]
readScanners [] = []
readScanners (line : rest)
    | "---" `isPrefixOf` line =
        let (beacons, others) = break ("---" `isPrefixOf`) rest
         in [read ("(" ++ beacon ++ ")") | beacon <- beacons, not (null beacon)] : readScanners others
    | otherwise = readScanners rest

allRotations :: [Rotation]
allRotations =
    -- The last 3 orders swap two axes, which mirrors the space, so the mirrored ones are skipped
    [ (a, b, c, signX, signY, signZ)
    | (i, (a, b, c)) <- zip [0 :: Int ..] [(0, 1, 2), (1, 2, 0), (2, 0, 1), (0, 2, 1), (2, 1, 0), (1, 0, 2)]
    , let orderSign = if i < 3 then 1 else -1
    , signX <- [1, -1]
    , signY <- [1, -1]
    , signZ <- [1, -1]
    , orderSign * signX * signY * signZ == 1
    ]

axis :: Int -> Point -> Int
axis 0 (x, _, _) = x
axis 1 (_, y, _) = y
axis _ (_, _, z) = z

rotate :: Rotation -> Point -> Point
rotate (a, b, c, signX, signY, signZ) beacon = (axis a beacon * signX, axis b beacon * signY, axis c beacon * signZ)

-- If 12 beacons match, the position of the second scanner seen from the first one
findOffset :: [Point] -> [Point] -> Maybe Point
findOffset known rotated = go Map.empty [(x1 - x2, y1 - y2, z1 - z2) | (x1, y1, z1) <- known, (x2, y2, z2) <- rotated]
  where
    go _ [] = Nothing
    go offsets (offset : rest)
        | count >= 12 = Just offset
        | otherwise = go (Map.insert offset count offsets) rest
      where
        count = Map.findWithDefault 0 offset offsets + 1 :: Int

-- Put every scanner in the coordinates of scanner 0
align :: Int -> [[Point]] -> [Point] -> [[Point]] -> ([[Point]], [Point])
align current aligned positions pending
    | current >= length aligned = (aligned, positions)
    | otherwise = align (current + 1) newAligned newPositions (reverse stillPending)
  where
    (newAligned, newPositions, stillPending) = foldl tryScanner (aligned, positions, []) pending
    tryScanner (doneScanners, donePositions, others) scanner =
        case [(rotated, offset) | rotation <- allRotations, let rotated = map (rotate rotation) scanner, Just offset <- [findOffset (aligned !! current) rotated]] of
            (rotated, offset@(dx, dy, dz)) : _ -> (doneScanners ++ [[(x + dx, y + dy, z + dz) | (x, y, z) <- rotated]], donePositions ++ [offset], others)
            [] -> (doneScanners, donePositions, scanner : others)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let scanners = readScanners fileContent
        (aligned, positions) = align 0 [head scanners] [(0, 0, 0)] (tail scanners)
        part1Res = Set.size (Set.fromList (concat aligned))
        part2Res = maximum [abs (x1 - x2) + abs (y1 - y2) + abs (z1 - z2) | (x1, y1, z1) <- positions, (x2, y2, z2) <- positions]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
