import qualified Data.ByteString.Char8 as BS8
import Data.Char (isSpace)
import Data.List (dropWhileEnd, isInfixOf)
import System.Environment (getArgs)

dragon :: BS8.ByteString -> Int -> BS8.ByteString
dragon content size
    | BS8.length content >= size = BS8.take size content
    | otherwise = dragon (BS8.concat [content, BS8.singleton '0', BS8.map flipBit (BS8.reverse content)]) size
  where
    flipBit bit = if bit == '0' then '1' else '0'

checksum :: BS8.ByteString -> String
checksum content =
    [if even (BS8.count '1' (BS8.take chunk (BS8.drop start content))) then '1' else '0' | start <- [0, chunk .. BS8.length content - 1]]
  where
    -- Each round halves the length until it's odd, so a checksum character comes
    -- from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    chunk = until (\size -> odd (BS8.length content `div` size)) (* 2) 1

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- BS8.pack . strip <$> readFile path

    -- The example fills a smaller disk
    let part1Res = checksum (dragon fileContent (if "example" `isInfixOf` path then 20 else 272))
        part2Res = checksum (dragon fileContent 35651584)

    putStrLn ("Part 1 res: " ++ part1Res)
    putStrLn ("Part 2 res: " ++ part2Res)

-- Python's strip: no whitespace at either end
strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace
