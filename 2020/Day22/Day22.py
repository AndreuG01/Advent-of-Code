import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

player_1, player_2 = [[int(val) for val in block.splitlines()[1:]] for block in file_content.split("\n\n")]


def score(deck) -> int:
    return sum((len(deck) - i) * card for i, card in enumerate(deck))


deck_1, deck_2 = deque(player_1), deque(player_2)
while deck_1 and deck_2:
    card_1, card_2 = deck_1.popleft(), deck_2.popleft()
    if card_1 > card_2:
        deck_1.extend([card_1, card_2])
    else:
        deck_2.extend([card_2, card_1])
part_1_res = score(deck_1 or deck_2)


def recursive_combat(deck_1: list, deck_2: list) -> tuple[int, list]:
    # Returns the winner and their deck
    deck_1, deck_2 = deque(deck_1), deque(deck_2)
    seen = set()
    while deck_1 and deck_2:
        state = (tuple(deck_1), tuple(deck_2))
        if state in seen:
            return 1, deck_1
        seen.add(state)

        card_1, card_2 = deck_1.popleft(), deck_2.popleft()
        if len(deck_1) >= card_1 and len(deck_2) >= card_2:
            winner, _ = recursive_combat(list(deck_1)[:card_1], list(deck_2)[:card_2])
        else:
            winner = 1 if card_1 > card_2 else 2

        if winner == 1:
            deck_1.extend([card_1, card_2])
        else:
            deck_2.extend([card_2, card_1])
    return (1, deck_1) if deck_1 else (2, deck_2)


part_2_res = score(recursive_combat(player_1, player_2)[1])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
