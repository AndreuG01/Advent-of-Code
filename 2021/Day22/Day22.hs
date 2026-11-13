import Data.Char (isDigit)
import Data.List (foldl', isPrefixOf)
import Data.Maybe (mapMaybe)
import System.Environment (getArgs)

-- x1, x2, y1, y2, z1, z2 and the sign of its volume
data Cuboid = Cuboid !Int !Int !Int !Int !Int !Int !Int

-- Every number in the text, with its sign
numbers :: String -> [Int]
numbers [] = []
numbers text@(char : rest)
    | isDigit char || (char == '-' && not (null rest) && isDigit (head rest)) =
        let (number, after) = span isDigit (if char == '-' then rest else text)
         in (if char == '-' then negate else id) (read number) : numbers after
    | otherwise = numbers rest

-- The overlap with other, with the opposite sign of cuboid, if they touch
overlap :: Cuboid -> Cuboid -> Maybe Cuboid
overlap (Cuboid ax1 ax2 ay1 ay2 az1 az2 sign) (Cuboid bx1 bx2 by1 by2 bz1 bz2 _)
    | x1 > x2 || y1 > y2 || z1 > z2 = Nothing
    | otherwise = Just (Cuboid x1 x2 y1 y2 z1 z2 (negate sign))
  where
    (x1, x2) = (max ax1 bx1, min ax2 bx2)
    (y1, y2) = (max ay1 by1, min ay2 by2)
    (z1, z2) = (max az1 bz1, min az2 bz2)

volume :: Cuboid -> Int
volume (Cuboid x1 x2 y1 y2 z1 z2 sign) = sign * (x2 - x1 + 1) * (y2 - y1 + 1) * (z2 - z1 + 1)

-- Every step cancels what it overlaps by adding the overlap with the opposite sign.
-- The cubes that are on is then the sum of all the signed volumes.
reboot :: [String] -> Bool -> Int
reboot fileContent onlySmall = sum (map volume (foldl' step [] fileContent))
  where
    step cuboids line
        | onlySmall && not (all (\value -> -50 <= value && value <= 50) values) = cuboids
        | otherwise = [cuboid | "on" `isPrefixOf` line] ++ mapMaybe (`overlap` cuboid) cuboids ++ cuboids
      where
        values@[x1, x2, y1, y2, z1, z2] = numbers line
        cuboid = Cuboid x1 x2 y1 y2 z1 z2 1

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let part1Res = reboot fileContent True
        part2Res = reboot fileContent False

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
