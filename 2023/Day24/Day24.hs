import Data.List (isInfixOf, tails)
import System.Environment (getArgs)

type Hailstone = [Int] -- px, py, pz, vx, vy, vz

splitOnAny :: String -> String -> [String]
splitOnAny seps text = case break (`elem` seps) text of
    (word, []) -> [word]
    (word, _ : rest) -> word : splitOnAny seps rest

-- From the rock's point of view it stands still and every hailstone flies straight
-- at it. So, for the right velocity, all the hailstones cross at the same point in
-- the x-y plane. Velocities are small, so try all of them
throwPosition :: [Hailstone] -> Int
throwPosition hailstones@([px1, py1, pz1, vx1, vy1, vz1] : [px2, py2, pz2, vx2, vy2, vz2] : _) =
    case results of
        (res : _) -> res
        [] -> 0
  where
    limit = 500
    results =
        [ x + y + z
        | rockVx <- [-limit .. limit]
        , rockVy <- [-limit .. limit]
        , let (dx1, dy1) = (vx1 - rockVx, vy1 - rockVy)
              (dx2, dy2) = (vx2 - rockVx, vy2 - rockVy)
              determinant = dx1 * dy2 - dy1 * dx2
              numerator1 = (px2 - px1) * dy2 - (py2 - py1) * dx2
              numerator2 = (px2 - px1) * dy1 - (py2 - py1) * dx1
        , determinant /= 0
        , numerator1 `rem` determinant == 0 && numerator2 `rem` determinant == 0
        , let time1 = numerator1 `quot` determinant
              time2 = numerator2 `quot` determinant
              x = px1 + time1 * dx1
              y = py1 + time1 * dy1
        , time1 >= 0 && time2 >= 0 && time1 /= time2
        , all (\[sx, sy, _, svx, svy, _] -> (x - sx) * (svy - rockVy) == (y - sy) * (svx - rockVx)) hailstones
        , -- Both hailstones are hit, which gives the velocity in z
          let rockVz = (pz1 + time1 * vz1 - pz2 - time2 * vz2) `quot` (time1 - time2)
              z = pz1 + time1 * (vz1 - rockVz)
        ]
throwPosition _ = 0

main :: IO ()
main = do
    [path] <- getArgs
    hailstones <- map (map read . splitOnAny ",@") . lines <$> readFile path :: IO [Hailstone]

    -- The example uses a smaller test area
    let (areaMin, areaMax) = if "example" `isInfixOf` path then (7.0, 27.0) else (200000000000000.0, 400000000000000.0) :: (Double, Double)

        crossInside [px1, py1, _, vx1, vy1, _] [px2, py2, _, vx2, vy2, _]
            | determinant == 0 = False -- Parallel paths
            | time1 < 0 || time2 < 0 = False -- The crossing is in the past
            | otherwise = areaMin <= x && x <= areaMax && areaMin <= y && y <= areaMax
          where
            determinant = vx1 * vy2 - vy1 * vx2
            -- Times at which each hailstone goes through the crossing point
            time1 = fromIntegral ((px2 - px1) * vy2 - (py2 - py1) * vx2) / fromIntegral determinant :: Double
            time2 = fromIntegral ((px2 - px1) * vy1 - (py2 - py1) * vx1) / fromIntegral determinant :: Double
            x = fromIntegral px1 + time1 * fromIntegral vx1
            y = fromIntegral py1 + time1 * fromIntegral vy1
        crossInside _ _ = False

        part1Res = length [() | (a : others) <- tails hailstones, b <- others, crossInside a b]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show (throwPosition hailstones))
