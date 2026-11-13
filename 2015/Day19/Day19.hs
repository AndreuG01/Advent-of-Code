import Data.Bits (shiftL, shiftR, xor, (.|.))
import Data.List (isInfixOf, isPrefixOf)
import qualified Data.Set as Set
import Data.Word (Word64)
import System.CPUTime (getCPUTime)
import System.Environment (getArgs)

type Rule = (String, String)

replaceFirst :: String -> String -> String -> String
replaceFirst old new text@(char : rest)
    | old `isPrefixOf` text = new ++ drop (length old) text
    | otherwise = char : replaceFirst old new rest
replaceFirst _ _ [] = []

-- Haskell's base has no random numbers: a small xorshift is enough to shuffle
xorshift :: Word64 -> Word64
xorshift x0 = x3
  where
    x1 = x0 `xor` (x0 `shiftL` 13)
    x2 = x1 `xor` (x1 `shiftR` 7)
    x3 = x2 `xor` (x2 `shiftL` 17)

shuffle :: Word64 -> [a] -> ([a], Word64)
shuffle seed [] = ([], seed)
shuffle seed items = (picked : rest, seed'')
  where
    seed' = xorshift seed
    (before, picked : after) = splitAt (fromIntegral (seed' `mod` fromIntegral (length items))) items
    (rest, seed'') = shuffle seed' (before ++ after)

-- Greedily undo replacements until "e", or Nothing if the path gets stuck
greedy :: [Rule] -> String -> Int -> Maybe Int
greedy rules curr steps
    | curr == "e" = Just steps
    | otherwise = case [replaceFirst target source curr | (source, target) <- rules, target `isInfixOf` curr] of
        (next : _) -> greedy rules next (steps + 1)
        [] -> Nothing

-- Work backwards from the molecule to "e". Every way down takes the same number
-- of steps, but a greedy path can get stuck, so restart with a new order if it does
fewestSteps :: Word64 -> [Rule] -> String -> Int
fewestSteps seed replacements molecule = case greedy rules molecule 0 of
    Just steps -> steps
    Nothing -> fewestSteps seed' replacements molecule
  where
    (rules, seed') = shuffle seed replacements

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- filter (not . null) . lines <$> readFile path

    let molecule = last fileContent
        replacements = [(source, target) | [source, "=>", target] <- map words fileContent]
        molecules =
            Set.fromList
                [ take i molecule ++ target ++ drop (i + length source) molecule
                | (source, target) <- replacements
                , i <- [0 .. length molecule - 1]
                , source `isPrefixOf` drop i molecule
                ]

    seed <- (.|. 1) . fromIntegral <$> getCPUTime
    putStrLn ("Part 1 res: " ++ show (Set.size molecules))
    putStrLn ("Part 2 res: " ++ show (fewestSteps seed replacements molecule))
