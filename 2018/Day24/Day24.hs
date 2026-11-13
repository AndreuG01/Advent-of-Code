import Data.Char (isDigit, isSpace)
import Data.List (dropWhileEnd, foldl', isPrefixOf, isSuffixOf, sortOn)
import qualified Data.IntMap.Strict as IntMap
import qualified Data.Set as Set
import System.Environment (getArgs)

strip :: String -> String
strip = dropWhileEnd isSpace . dropWhile isSpace

-- Every run of digits in the text
naturals :: String -> [Int]
naturals [] = []
naturals text@(c : rest)
    | isDigit c = let (digits, after) = span isDigit text in read digits : naturals after
    | otherwise = naturals rest

splitOn :: String -> String -> [String]
splitOn separator = go ""
  where
    go current [] = [reverse current]
    go current text@(c : rest)
        | separator `isPrefixOf` text = reverse current : go "" (drop (length separator) text)
        | otherwise = go (c : current) rest

data Group = Group
    { army :: String
    , units :: Int
    , hp :: Int
    , damage :: Int
    , initiative :: Int
    , damageType :: String
    , weak :: [String]
    , immune :: [String]
    }

readGroup :: String -> String -> Group
readGroup armyName line =
    Group armyName unitCount hitPoints attack order attackType (traitsOf "weak") (traitsOf "immune")
  where
    [unitCount, hitPoints, attack, order] = naturals (filter (`notElem` "()") line)
    attackType = last (takeWhile (/= "damage") (words line))
    traits = case break (== '(') line of
        (_, '(' : rest) -> splitOn "; " (takeWhile (/= ')') rest)
        _ -> []
    traitsOf kind = concat [splitOn ", " types | trait <- traits, let (k, types) = splitTrait trait, k == kind]
    splitTrait trait = let [k, types] = splitOn " to " trait in (k, types)

effectivePower :: Group -> Int
effectivePower group = units group * damage group

damageTo :: Group -> Group -> Int
damageTo group other
    | damageType group `elem` immune other = 0
    | damageType group `elem` weak other = 2 * effectivePower group
    | otherwise = effectivePower group

-- Returns (the winning army, or Nothing if nobody can win, and its units left)
fight :: [Group] -> Maybe (String, Int)
fight initial = go (IntMap.fromList (zip [0 ..] initial))
  where
    go groups
        | Set.size (Set.fromList (map army (IntMap.elems groups))) /= 2 =
            let alive@(first : _) = IntMap.elems groups in Just (army first, sum (map units alive))
        | killed == 0 = Nothing -- Neither side can hurt the other any more
        | otherwise = go (IntMap.filter ((> 0) . units) afterAttack)
      where
        -- Target selection
        selectionOrder = sortOn (\(_, g) -> (-(effectivePower g), -(initiative g))) (IntMap.toList groups)
        select (targets, chosen) (i, group) =
            case [ (j, other)
                 | (j, other) <- IntMap.toList groups
                 , army other /= army group
                 , not (Set.member j chosen)
                 , damageTo group other > 0
                 ] of
                [] -> (targets, chosen)
                options ->
                    let key (_, o) = (damageTo group o, effectivePower o, initiative o)
                        (j, _) = foldl1 (\best o -> if key o > key best then o else best) options
                     in (IntMap.insert i j targets, Set.insert j chosen)
        (targets, _) = foldl' select (IntMap.empty, Set.empty) selectionOrder

        -- Attacking
        attackOrder = map fst (sortOn (\(_, g) -> -(initiative g)) (IntMap.toList groups))
        attackStep (current, total) i =
            let group = current IntMap.! i
             in case IntMap.lookup i targets of
                    Just j | units group > 0 ->
                        let target = current IntMap.! j
                            losses = min (damageTo group target `div` hp target) (units target)
                         in (IntMap.insert j target {units = units target - losses} current, total + losses)
                    _ -> (current, total)
        (afterAttack, killed) = foldl' attackStep (groups, 0) attackOrder

main :: IO ()
main = do
    [path] <- getArgs
    fileContent <- strip <$> readFile path

    let readGroups boost =
            [ if armyName == "Immune System" then group {damage = damage group + boost} else group
            | block <- splitOn "\n\n" fileContent
            , let (header : groupLines) = lines block
            , let armyName = if ":" `isSuffixOf` header then init header else header
            , line <- groupLines
            , let group = readGroup armyName line
            ]

        Just (_, part1Res) = fight (readGroups 0)
        (part2Res : _) = [left | boost <- [1 ..], Just ("Immune System", left) <- [fight (readGroups boost)]]

    putStrLn ("Part 1 res: " ++ show part1Res)
    putStrLn ("Part 2 res: " ++ show part2Res)
