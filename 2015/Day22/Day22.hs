import Data.List (isInfixOf)
import qualified Data.Set as Set
import System.Environment (getArgs)

-- (spent, hp, mana, boss hp, shield, poison, recharge)
type State = (Int, Int, Int, Int, Int, Int, Int)

-- Returns the state after the effects, and the armor they give this turn
applyEffects :: State -> (State, Int)
applyEffects (spent, hp, mana, boss, shield, poison, recharge) =
    ( ( spent
      , hp
      , if recharge > 0 then mana + 101 else mana
      , if poison > 0 then boss - 3 else boss
      , max (shield - 1) 0
      , max (poison - 1) 0
      , max (recharge - 1) 0
      )
    , if shield > 0 then 7 else 0
    )

-- Every spell that can be cast now, as the state right after casting it
castSpells :: State -> [State]
castSpells (spent, hp, mana, boss, shield, poison, recharge) =
    [ option
    | (cost, option) <-
        [ (53, (spent + 53, hp, mana - 53, boss - 4, shield, poison, recharge)) -- Magic Missile
        , (73, (spent + 73, hp + 2, mana - 73, boss - 2, shield, poison, recharge)) -- Drain
        ]
            ++ [(113, (spent + 113, hp, mana - 113, boss, 6, poison, recharge)) | shield == 0]
            ++ [(173, (spent + 173, hp, mana - 173, boss, shield, 6, recharge)) | poison == 0]
            ++ [(229, (spent + 229, hp, mana - 229, boss, shield, poison, 5)) | recharge == 0]
    , cost <= mana
    ]

-- Dijkstra: always continue from the fight that has spent the least mana so far,
-- so the first won fight taken from the queue is the cheapest one. A Set is the queue
leastMana :: Int -> Int -> Int -> Int -> Bool -> Maybe Int
leastMana playerHp playerMana bossHp bossDamage hard = search (Set.singleton (0, playerHp, playerMana, bossHp, 0, 0, 0)) Set.empty
  where
    search queue seen = case Set.minView queue of
        Nothing -> Nothing
        Just (state@(spent, _, _, boss, _, _, _), rest)
            | boss <= 0 -> Just spent
            | state `Set.member` seen -> search rest seen
            | otherwise -> search (foldr Set.insert rest (nextStates state)) (Set.insert state seen)

    nextStates (spent, hp, mana, boss, shield, poison, recharge)
        -- Part 2: lose 1 HP at the start of each player turn, before effects
        | hpNow <= 0 = []
        | boss' <= 0 = [afterEffects]
        | otherwise = concatMap bossTurn (castSpells afterEffects)
      where
        hpNow = if hard then hp - 1 else hp
        (afterEffects@(_, _, _, boss', _, _, _), _) = applyEffects (spent, hpNow, mana, boss, shield, poison, recharge)

    bossTurn state
        | boss' > 0 && hp' <= 0 = []
        | otherwise = [(spent', hp', mana', boss', shield', poison', recharge')]
      where
        ((spent', hp0, mana', boss', shield', poison', recharge'), armor) = applyEffects state
        hp' = if boss' > 0 then hp0 - max 1 (bossDamage - armor) else hp0

showMana :: Maybe Int -> String
showMana = maybe "None" show

main :: IO ()
main = do
    [path] <- getArgs
    [bossHp, bossDamage] <- map (read . last . words) . filter (not . null) . lines <$> readFile path

    -- The puzzle's examples use a weaker player
    let (playerHp, playerMana) = if "example" `isInfixOf` path then (10, 250) else (50, 500)

    putStrLn ("Part 1 res: " ++ showMana (leastMana playerHp playerMana bossHp bossDamage False))
    putStrLn ("Part 2 res: " ++ showMana (leastMana playerHp playerMana bossHp bossDamage True))
