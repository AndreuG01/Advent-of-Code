import qualified Data.Map.Strict as Map
import qualified Data.Sequence as Seq
import System.Environment (getArgs)

data Machine = Machine
    { types :: Map.Map String Char -- name -> '%', '&' or 'b'
    , destinations :: Map.Map String [String]
    , flipFlops :: Map.Map String Bool
    , memory :: Map.Map String (Map.Map String Bool)
    , feeder :: Maybe String
    , firstHigh :: Map.Map String Int -- input of the feeder -> first button press in which it sends a high pulse
    }

splitOnText :: String -> String -> [String]
splitOnText sep text = go text ""
  where
    go [] word = [reverse word]
    go rest@(c : cs) word
        | take (length sep) rest == sep = reverse word : go (drop (length sep) rest) ""
        | otherwise = go cs (c : word)

-- Returns the machine after the press, and the number of low and high pulses sent
pushButton :: Int -> Machine -> (Machine, Int, Int)
pushButton press start = go start (Seq.singleton ("button", "broadcaster", False)) 0 0
  where
    go machine queue low high = case Seq.viewl queue of
        Seq.EmptyL -> (machine, low, high)
        (source, name, pulse) Seq.:< rest ->
            let counted
                    | pulse && Just name == feeder machine = machine {firstHigh = Map.insertWith (\_ old -> old) source press (firstHigh machine)}
                    | otherwise = machine
                (newLow, newHigh) = if pulse then (low, high + 1) else (low + 1, high)
                send newMachine newPulse = go newMachine (foldl (Seq.|>) rest [(name, other, newPulse) | other <- destinations newMachine Map.! name]) newLow newHigh
             in case Map.lookup name (types counted) of
                    Nothing -> go counted rest newLow newHigh -- An untyped module, like output
                    Just 'b' -> send counted pulse
                    Just '%'
                        | pulse -> go counted rest newLow newHigh
                        | otherwise ->
                            let state = not (flipFlops counted Map.! name)
                             in send counted {flipFlops = Map.insert name state (flipFlops counted)} state
                    Just _ ->
                        let inputs = Map.insert source pulse (memory counted Map.! name)
                         in send counted {memory = Map.insert name inputs (memory counted)} (not (and (Map.elems inputs)))

main :: IO ()
main = do
    [path] <- getArgs
    modules <- map (\line -> let [name, targets] = splitOnText " -> " line in (name, splitOnText ", " targets)) . lines <$> readFile path

    let named = [if name == "broadcaster" then ('b', name, targets) else (head name, tail name, targets) | (name, targets) <- modules]
        wires = [(name, other) | (_, name, targets) <- named, other <- targets]
        conjunctions = [name | ('&', name, _) <- named]
        machine =
            Machine
                { types = Map.fromList [(name, moduleType) | (moduleType, name, _) <- named]
                , destinations = Map.fromList [(name, targets) | (_, name, targets) <- named]
                , flipFlops = Map.fromList [(name, False) | ('%', name, _) <- named]
                , memory = Map.fromList [(name, Map.fromList [(source, False) | (source, other) <- wires, other == name]) | name <- conjunctions]
                , feeder = case [name | (name, "rx") <- wires] of
                    (name : _) -> Just name
                    [] -> Nothing
                , firstHigh = Map.empty
                }

        presses = scanl (\(current, _, _) press -> pushButton press current) (machine, 0, 0) [1 ..]
        part1Res = sum [low | (_, low, _) <- take 1000 (tail presses)] * sum [high | (_, _, high) <- take 1000 (tail presses)]

        -- The examples have no rx module
        part2Res = case feeder machine of
            Nothing -> 0
            Just name ->
                let needed = Map.size (memory machine Map.! name)
                    (done, _, _) = head (dropWhile (\(current, _, _) -> Map.size (firstHigh current) < needed) (drop 1000 presses))
                 in foldl lcm 1 (Map.elems (firstHigh done))

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
