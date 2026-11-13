import Data.Array
import Data.List (dropWhileEnd, foldl', sortOn)
import qualified Data.Map.Strict as Map
import Data.Maybe (isNothing)
import System.Environment (getArgs)

data Cart = Cart {cx :: Int, cy :: Int, dx :: Int, dy :: Int, turns :: Int, crashed :: Bool}

type Grid = Array (Int, Int) Char

move :: Grid -> Cart -> Cart
move grid cart = turn (grid ! (y, x)) cart {cx = x, cy = y}
  where
    x = cx cart + dx cart
    y = cy cart + dy cart
    turn '/' c = c {dx = -dy c, dy = -dx c}
    turn '\\' c = c {dx = dy c, dy = dx c}
    turn '+' c
        -- Left, straight, right, and again
        | turns c `mod` 3 == 0 = c {dx = dy c, dy = -dx c, turns = turns c + 1}
        | turns c `mod` 3 == 2 = c {dx = -dy c, dy = dx c, turns = turns c + 1}
        | otherwise = c {turns = turns c + 1}
    turn _ c = c

-- One tick: the carts move in reading order. Returns the carts left and the first crash, if any
tick :: Grid -> Map.Map Int Cart -> (Map.Map Int Cart, Maybe (Int, Int))
tick grid carts = (Map.filter (not . crashed) moved, firstCrash)
  where
    order = map fst (sortOn (\(_, c) -> (cy c, cx c)) (Map.toList carts))
    (moved, firstCrash) = foldl' step (carts, Nothing) order
    step (current, crash) cartId
        | crashed cart = (current, crash)
        | otherwise = case hit of
            [] -> (Map.insert cartId cart' current, crash)
            (otherId : _) ->
                let marked = Map.adjust (\c -> c {crashed = True}) otherId (Map.insert cartId cart' {crashed = True} current)
                 in (marked, if isNothing crash then Just (cx cart', cy cart') else crash)
      where
        cart = current Map.! cartId
        cart' = move grid cart
        hit = [i | (i, other) <- Map.toList current, i /= cartId, not (crashed other), cx other == cx cart', cy other == cy cart']

main :: IO ()
main = do
    [path] <- getArgs
    -- Not stripped: the spaces at the start of the lines are part of the map
    fileContent <- dropWhileEnd (== '\n') <$> readFile path

    let rows = lines fileContent
        width = maximum (map length rows)
        grid = listArray ((0, 0), (length rows - 1, width - 1)) (concat [take width (row ++ repeat ' ') | row <- rows])

        directions = [('^', (0, -1)), ('>', (1, 0)), ('v', (0, 1)), ('<', (-1, 0))]
        carts = Map.fromList (zip [0 ..] [Cart x y ddx ddy 0 False | ((y, x), cell) <- assocs grid, Just (ddx, ddy) <- [lookup cell directions]])

        run current firstCrash
            | Map.size current <= 1 = (current, firstCrash)
            | otherwise =
                let (next, crash) = tick grid current
                 in run next (if isNothing firstCrash then crash else firstCrash)
        (lastCarts, Just (crashX, crashY)) = run carts Nothing
        [lastCart] = Map.elems lastCarts

        part1Res = show crashX ++ "," ++ show crashY
        part2Res = show (cx lastCart) ++ "," ++ show (cy lastCart)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)
