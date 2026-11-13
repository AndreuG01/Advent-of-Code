import Control.Monad (forM_)
import Control.Monad.ST (ST, runST)
import Data.Array.ST (STUArray, newArray, readArray, writeArray)
import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every run of digits in the text
naturals :: String -> [Int]
naturals [] = []
naturals text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : naturals after
    | otherwise = naturals rest

-- The water can go past the clay on the sides, and the spring can be outside of it
margin :: Int
margin = 3

-- Returns (tiles reached by the water, tiles of water at rest)
flow :: [((Int, Int), Char)] -> (Int, Int)
flow clay = runST $ do
    let minX = minimum (500 : map (fst . fst) clay) - margin
        maxX = maximum (500 : map (fst . fst) clay) + margin
        minY = minimum (map (snd . fst) clay)
        maxY = maximum (map (snd . fst) clay)

    -- '#' clay, '|' water passing through, '~' water at rest, '.' sand
    ground <- newArray ((minX, 0), (maxX, maxY + 1)) '.' :: ST s (STUArray s (Int, Int) Char)
    forM_ clay $ \(position, cell) -> writeArray ground position cell

    let at x y = readArray ground (x, y)
        solid x y = (`elem` "#~") <$> at x y

        -- Walk sideways on top of something solid.
        -- Returns the last x reached and whether a wall stopped the water
        spread x y step = do
            next <- at (x + step) y
            if next == '#'
                then return (x, True)
                else do
                    below <- solid (x + step) (y + 1)
                    if below then spread (x + step) y step else return (x + step, False)

        -- Fall until landing on something, or leaving the map
        fall x y = do
            below <- at x (y + 1)
            belowSolid <- solid x (y + 1)
            if y < maxY && not belowSolid && below /= '|'
                then writeArray ground (x, y + 1) '|' >> fall x (y + 1)
                else return y

        -- Fill row by row until the water finds a way out
        fill x y = do
            (left, leftWall) <- spread x y (-1)
            (right, rightWall) <- spread x y 1
            let cell = if leftWall && rightWall then '~' else '|'
            forM_ [left .. right] $ \column -> writeArray ground (column, y) cell
            if cell == '|' then return (y, left, leftWall, right, rightWall) else fill x (y - 1)

        pour [] = return ()
        pour ((x, startY) : sources) = do
            y <- fall x startY
            below <- at x (y + 1)
            if y >= maxY || below == '|'
                then pour sources
                else do
                    (y', left, leftWall, right, rightWall) <- fill x y
                    -- Like the Python, the left source is pushed first and popped last
                    let newSources = [(right, y') | not rightWall] ++ [(left, y') | not leftWall]
                    pour (newSources ++ sources)

    pour [(500, 0)]

    cells <- mapM (\y -> mapM (\x -> at x y) [minX .. maxX]) [minY .. maxY]
    let tiles = concat cells
    return (length (filter (`elem` "|~") tiles), length (filter (== '~') tiles))

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let clay =
            [ (position, '#')
            | line <- lines fileContent
            , let [first, low, high] = naturals line
            , other <- [low .. high]
            , let position = if take 1 line == "x" then (first, other) else (other, first)
            ]
        (part1Res, part2Res) = flow clay

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
