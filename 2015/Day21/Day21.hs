import Data.List (subsequences)
import System.Environment (getArgs)

-- (cost, damage, armor)
type Item = (Int, Int, Int)

weapons, armors, rings :: [Item]
weapons = [(8, 4, 0), (10, 5, 0), (25, 6, 0), (40, 7, 0), (74, 8, 0)]
armors = [(13, 0, 1), (31, 0, 2), (53, 0, 3), (75, 0, 4), (102, 0, 5)]
rings = [(25, 1, 0), (50, 2, 0), (100, 3, 0), (20, 0, 1), (40, 0, 2), (80, 0, 3)]

playerWins :: Int -> Int -> Int -> Int -> Int -> Int -> Bool
playerWins playerHp playerDamage playerArmor bossHp bossDamage bossArmor
    | bossHp' <= 0 = True
    | playerHp' <= 0 = False
    | otherwise = playerWins playerHp' playerDamage playerArmor bossHp' bossDamage bossArmor
  where
    bossHp' = bossHp - max 1 (playerDamage - bossArmor)
    playerHp' = playerHp - max 1 (bossDamage - playerArmor)

-- Exactly 1 weapon, 0 or 1 armor, 0 to 2 rings
loadouts :: [[Item]]
loadouts =
    [ weapon : armor ++ ring
    | weapon <- weapons
    , armor <- [] : map pure armors
    , ring <- filter ((<= 2) . length) (subsequences rings)
    ]

main :: IO ()
main = do
    [path] <- getArgs
    [bossHp, bossDamage, bossArmor] <- map (read . last . words) . filter (not . null) . lines <$> readFile path

    let fights =
            [ (playerWins 100 damage armor bossHp bossDamage bossArmor, cost)
            | items <- loadouts
            , let cost = sum [c | (c, _, _) <- items]
            , let damage = sum [d | (_, d, _) <- items]
            , let armor = sum [a | (_, _, a) <- items]
            ]
        part1Res = minimum [cost | (True, cost) <- fights]
        part2Res = maximum (0 : [cost | (False, cost) <- fights])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
