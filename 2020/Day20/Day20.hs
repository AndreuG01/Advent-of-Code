import Data.Array
import Data.Char (isSpace)
import Data.List (dropWhileEnd, isPrefixOf, transpose)
import qualified Data.Map as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- The pieces of the text between every separator
splitOn :: String -> String -> [String]
splitOn separator text = case breakOn text of
    (piece, Nothing) -> [piece]
    (piece, Just rest) -> piece : splitOn separator rest
  where
    breakOn [] = ([], Nothing)
    breakOn rest@(char : chars)
        | separator `isPrefixOf` rest = ([], Just (drop (length separator) rest))
        | otherwise = let (piece, after) = breakOn chars in (char : piece, after)

type Tile = [String]

-- Top, right, bottom and left
borders :: Tile -> [String]
borders tile = [head tile, map last tile, last tile, map head tile]

-- A flipped tile has its border reversed, so both ways count as the same border
canonical :: String -> String
canonical border = min border (reverse border)

rotate :: Tile -> Tile
rotate = map reverse . transpose

-- The four rotations of the tile, and the same flipped
orientations :: Tile -> [Tile]
orientations tile = concat [[turned, map reverse turned] | turned <- take 4 (tail (iterate rotate tile))]

monster :: [String]
monster =
    [ "                  # "
    , "#    ##    ##    ###"
    , " #  #  #  #  #  #   "
    ]

-- The rough cells of the picture, if it has monsters
roughness :: Tile -> Maybe Int
roughness picture
    | Set.null found = Nothing
    | otherwise = Just (length (filter (== '#') (concat picture)) - Set.size found)
  where
    size = length picture
    cells = listArray ((0, 0), (size - 1, size - 1)) (concat picture)
    monsterCells = [(r, c) | (r, line) <- zip [0 ..] monster, (c, char) <- zip [0 ..] line, char == '#']
    found =
        Set.fromList
            [ (row + r, col + c)
            | row <- [0 .. size - length monster]
            , col <- [0 .. size - length (head monster)]
            , all (\(r, c) -> cells ! (row + r, col + c) == '#') monsterCells
            , (r, c) <- monsterCells
            ]

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let parsed = [(read (init (drop 5 header)), rest) | block <- splitOn "\n\n" fileContent, let (header : rest) = lines block] :: [(Int, Tile)]
        tiles = Map.fromList parsed

        -- tilesWith[border] = the IDs of the tiles that have that border
        tilesWith = Map.fromListWith (flip (++)) [(canonical border, [tileId]) | (tileId, tile) <- parsed, border <- borders tile]
        isOuter border = length (tilesWith Map.! canonical border) == 1

        -- The corners are the tiles with two borders that match nothing
        corners = [tileId | (tileId, tile) <- parsed, length (filter isOuter (borders tile)) == 2]
        part1Res = product corners

        -- The other tile with that border, turned so its side (0 top, 3 left) is that border
        neighbour (tileId, tile) side from = head [(otherId, turned) | otherId <- tilesWith Map.! canonical border, otherId /= tileId, turned <- orientations (tiles Map.! otherId), borders turned !! side == border]
          where
            border = borders tile !! from

        -- Part 2: start at a corner turned to be the top left one, and go on from there
        size = round (sqrt (fromIntegral (length parsed) :: Double)) :: Int
        firstTile = head [tile | tile <- orientations (tiles Map.! head corners), isOuter (borders tile !! 0), isOuter (borders tile !! 3)]
        firstColumn = take size (iterate (\current -> neighbour current 0 2) (head corners, firstTile))
        tileRows = [map snd (take size (iterate (\current -> neighbour current 3 1) first)) | first <- firstColumn]

        -- Without the borders of the tiles
        trim = init . tail
        image = concat [[concatMap (trim . (!! line)) row | line <- [1 .. length firstTile - 2]] | row <- tileRows]

        -- Only one orientation of the image has monsters
        part2Res = last (0 : [rough | Just rough <- map roughness (orientations image)])

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
