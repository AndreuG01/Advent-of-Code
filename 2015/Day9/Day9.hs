import Data.List (nub, permutations)
import qualified Data.Map as Map
import System.Environment (getArgs)

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map words . filter (not . null) . lines <$> readFile path

    -- e.g. "London to Dublin = 464". Distances work both ways, so store each pair in both directions
    let distances = Map.fromList (concat [[((a, b), read dist), ((b, a), read dist)] | [a, _, b, _, dist] <- fileContent])
        cities = nub (concat [[a, b] | [a, _, b, _, _] <- fileContent])
        -- Few cities (8! = 40320 orders), so trying every order is fast enough
        routeLengths = [sum (zipWith (curry (distances Map.!)) route (drop 1 route)) | route <- permutations cities] :: [Int]

    putStrLn ("Part 1 res: " ++ show (minimum routeLengths))
    putStrLn ("Part 2 res: " ++ show (maximum routeLengths))
