import qualified Data.ByteString.Char8 as B
import qualified Data.Map.Strict as Map
import qualified Data.Set as Set
import System.Environment (getArgs)

hallway :: Int
hallway = 11

roomColumns :: [Int]
roomColumns = [2, 4, 6, 8]

stepEnergy :: [Int]
stepEnergy = [1, 10, 100, 1000]

-- The burrow is the 11 hallway positions and then each room from top to bottom
type Burrow = B.ByteString

hallwayClear :: Burrow -> Int -> Int -> Bool
hallwayClear burrow start end =
    -- start itself is not checked, as the amphipod moving can be there
    all ((== '.') . B.index burrow) (if start < end then [start + 1 .. end] else [end .. start - 1])

swap :: Burrow -> Int -> Int -> Burrow
swap burrow first second = B.pack [B.index burrow (pick i) | i <- [0 .. B.length burrow - 1]]
  where
    pick i
        | i == first = second
        | i == second = first
        | otherwise = i

roomOf :: Char -> Int
roomOf amphipod = fromEnum amphipod - fromEnum 'A'

nextMoves :: Int -> Burrow -> [(Int, Burrow)]
nextMoves depth burrow = intoRoom ++ outOfRoom
  where
    roomContent room = [B.index burrow (hallway + room * depth + i) | i <- [0 .. depth - 1]]

    -- From the hallway into its room, only if the room has no strangers
    intoRoom =
        [ (steps * stepEnergy !! room, swap burrow position (hallway + room * depth + spot))
        | position <- [0 .. hallway - 1]
        , let amphipod = B.index burrow position
        , amphipod /= '.'
        , let room = roomOf amphipod
              content = roomContent room
        , all (`elem` ['.', amphipod]) content
        , hallwayClear burrow position (roomColumns !! room)
        , let spot = last [i | (i, occupant) <- zip [0 ..] content, occupant == '.']
              steps = abs (position - roomColumns !! room) + spot + 1
        ]

    -- From the top of a room to the hallway, unless everybody there is already home
    outOfRoom =
        [ (steps * stepEnergy !! roomOf amphipod, swap burrow (hallway + room * depth + top) position)
        | room <- [0 .. 3]
        , let content = roomContent room
              occupants = filter (/= '.') content
        , any (/= toEnum (fromEnum 'A' + room)) occupants
        , let top = depth - length occupants
              amphipod = content !! top
        , position <- [0 .. hallway - 1]
        , position `notElem` roomColumns
        , B.index burrow (roomColumns !! room) == '.'
        , hallwayClear burrow (roomColumns !! room) position
        , let steps = abs (position - roomColumns !! room) + top + 1
        ]

leastEnergy :: [String] -> Int
leastEnergy rows = go (Set.singleton (0, start)) (Map.singleton start 0)
  where
    depth = length rows
    start = B.pack (replicate hallway '.' ++ [row !! (3 + 2 * room) | room <- [0 .. 3], row <- rows])
    goal = B.pack (replicate hallway '.' ++ concat [replicate depth amphipod | amphipod <- "ABCD"])

    -- Dijkstra: always continue from the burrow that has spent the least energy so far
    go queue bestEnergy = case Set.minView queue of
        Nothing -> -1
        Just ((energy, burrow), rest)
            | burrow == goal -> energy
            | energy > bestEnergy Map.! burrow -> go rest bestEnergy
            | otherwise -> uncurry go (foldl relax (rest, bestEnergy) (nextMoves depth burrow))
          where
            relax (pending, best) (moveEnergy, next)
                | maybe True (nextEnergy <) (Map.lookup next best) = (Set.insert (nextEnergy, next) pending, Map.insert next nextEnergy best)
                | otherwise = (pending, best)
              where
                nextEnergy = energy + moveEnergy

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- lines <$> readFile path

    let rows = [line | line <- fileContent, length (filter (`elem` "ABCD") line) == 4]
        part1Res = leastEnergy rows
        -- The two folded lines of the diagram go between the two rows of the input
        part2Res = leastEnergy [head rows, "  #D#C#B#A#", "  #D#B#A#C#", rows !! 1]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
