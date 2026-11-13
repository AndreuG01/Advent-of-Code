import Data.Char (digitToInt, isSpace)
import Data.List (dropWhileEnd)
import System.Environment (getArgs)

-- Free cells are -1, the rest hold the id of their file
checksum :: [Int] -> Int
checksum disk = sum [i * fileId | (i, fileId) <- zip [0 ..] disk, fileId /= -1]

-- Moving the last file block into the first free cell, again and again, ends
-- with the first `used` cells full: the free cells among them get, in order,
-- the file blocks found after them, taken from the end
part1 :: [Int] -> Int
part1 disk = checksum (fill (take used disk) fromEnd)
  where
    used = length (filter (/= -1) disk)
    fromEnd = reverse [fileId | fileId <- drop used disk, fileId /= -1]
    fill (-1 : rest) (block : blocks) = block : fill rest blocks
    fill (cell : rest) blocks = cell : fill rest blocks
    fill [] _ = []

-- The leftmost free slot before the file where it fits, and the slots once it's used
moveFile :: [(Int, Int)] -> (Int, Int) -> (Maybe Int, [(Int, Int)])
moveFile [] _ = (Nothing, [])
moveFile (slot@(slotStart, slotLength) : rest) file@(fileStart, fileLength)
    | fileStart <= slotStart = (Nothing, slot : rest)
    | fileLength <= slotLength =
        (Just slotStart, if fileLength == slotLength then rest else (slotStart + fileLength, slotLength - fileLength) : rest)
    | otherwise = case moveFile rest file of
        (found, rest') -> (found, slot : rest')

-- Every file moves at most once, from the last to the first, so its checksum
-- only depends on where it ends
part2 :: [(Int, Int)] -> [(Int, Int, Int)] -> Int
part2 slots files = go slots (reverse files) 0
  where
    go _ [] total = total
    go available ((fileId, start, len) : rest) total =
        case moveFile available (start, len) of
            (found, available') ->
                let newStart = maybe start id found
                    total' = total + fileId * (newStart * len + len * (len - 1) `div` 2)
                 in total' `seq` go available' rest total'

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- dropWhileEnd isSpace <$> readFile path

    let lengths = map digitToInt fileContent
        starts = scanl (+) 0 lengths
        blocks = zip3 [0 :: Int ..] starts lengths
        disk = concat [replicate len (if even i then i `div` 2 else -1) | (i, _, len) <- blocks]
        files = [(i `div` 2, start, len) | (i, start, len) <- blocks, even i, len > 0] -- (id, start, length)
        slots = [(start, len) | (i, start, len) <- blocks, odd i, len > 0]

    putStrLn ("Part 1 res: " ++ show (part1 disk))
    putStrLn ("Part 2 res: " ++ show (part2 slots files))
