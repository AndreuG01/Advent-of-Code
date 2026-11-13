import Control.Monad (forM_)
import Data.Array.ST (newArray, readArray, runSTUArray, writeArray)
import Data.Array.Unboxed (UArray, elems)
import System.Environment (getArgs)

data Instruction = Instruction String (Int, Int) (Int, Int)

parsePoint :: String -> (Int, Int)
parsePoint text = (read x, read y)
  where
    (x, _ : y) = break (== ',') text

parse :: String -> Instruction
parse line = case words line of
    ["toggle", from, _, to] -> Instruction "toggle" (parsePoint from) (parsePoint to)
    [_, action, from, _, to] -> Instruction action (parsePoint from) (parsePoint to)
    _ -> error ("Invalid line: " ++ line)

-- Part 1 lights are on or off
points :: String -> Int -> Int
points "off" _ = 0
points "on" _ = 1
points _ light = 1 - light

-- Part 2 lights have a brightness
points2 :: String -> Int -> Int
points2 "off" light = max 0 (light - 1)
points2 "on" light = light + 1
points2 _ light = light + 2

-- Lists are too slow for a million lights, so this uses a mutable array
totalLight :: (String -> Int -> Int) -> [Instruction] -> Int
totalLight rule instructions = sum (elems grid)
  where
    grid :: UArray (Int, Int) Int
    grid = runSTUArray $ do
        lights <- newArray ((0, 0), (999, 999)) 0
        forM_ instructions $ \(Instruction action (fX, fY) (tX, tY)) ->
            forM_ [fX .. tX] $ \x ->
                forM_ [fY .. tY] $ \y -> do
                    light <- readArray lights (x, y)
                    writeArray lights (x, y) (rule action light)
        return lights

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- map parse . filter (not . null) . lines <$> readFile path

    putStrLn ("Part 1 res: " ++ show (totalLight points fileContent))
    putStrLn ("Part 2 res: " ++ show (totalLight points2 fileContent))
