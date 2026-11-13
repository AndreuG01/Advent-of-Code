import Data.Char (isDigit)
import Data.List (minimumBy)
import qualified Data.Map.Strict as Map
import Data.Ord (comparing)
import System.Environment (getArgs)

data Particle = Particle {position :: [Int], velocity :: [Int], acceleration :: [Int]}

numbers :: String -> [Int]
numbers text = case dropWhile (\char -> char /= '-' && not (isDigit char)) text of
    [] -> []
    '-' : rest -> let (digits, after) = span isDigit rest in negate (read digits) : numbers after
    rest -> let (digits, after) = span isDigit rest in read digits : numbers after

-- e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
parseParticle :: String -> Particle
parseParticle line = Particle (take 3 values) (take 3 (drop 3 values)) (drop 6 values)
  where
    values = numbers line

-- After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
-- and compare distances. Comparing |a| alone is not enough: particles can tie.
distanceAfter :: Int -> Particle -> Int
distanceAfter ticks (Particle p v a) =
    sum [abs (pi + vi * ticks + ai * ticks * (ticks + 1) `div` 2) | (pi, vi, ai) <- zip3 p v a]

tick :: [Particle] -> [Particle]
tick particles = filter (\particle -> places Map.! position particle == 1) moved
  where
    moved = [Particle (zipWith (+) p newV) newV a | Particle p v a <- particles, let newV = zipWith (+) v a]
    places = Map.fromListWith (+) [(position particle, 1 :: Int) | particle <- moved]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- readFile path

    let particles = map parseParticle (lines fileContent)
        -- minimumBy keeps the first of equal particles, like Python's min
        part1Res = fst (minimumBy (comparing (distanceAfter 1000000 . snd)) (zip [0 :: Int ..] particles))
        -- Part 2: tick until collisions are long over
        part2Res = length (iterate tick particles !! 1000)

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
