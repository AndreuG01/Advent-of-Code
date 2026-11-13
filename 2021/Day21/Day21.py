import sys
from functools import cache

file_content = open(sys.argv[1]).read().splitlines()

# How many of the 27 ways of rolling three times give each total, starting at total 3
ROLL_WAYS = [1, 3, 6, 7, 6, 3, 1]

# From 0 to 9, so it can wrap with %
start = [int(line.split(": ")[1]) - 1 for line in file_content]

positions = list(start)
scores = [0, 0]
rolls = 0
player = 0
while True:
    total = 0
    for _ in range(3):
        total += rolls % 100 + 1
        rolls += 1
    positions[player] = (positions[player] + total) % 10
    scores[player] += positions[player] + 1
    if scores[player] >= 1000:
        part_1_res = scores[1 - player] * rolls
        break
    player = 1 - player


@cache
def count_wins(position: int, score: int, other_position: int, other_score: int) -> tuple:
    # Returns the universes won by (the player about to move, the other player)
    wins = 0
    other_wins = 0
    for i, ways in enumerate(ROLL_WAYS):
        new_position = (position + i + 3) % 10
        new_score = score + new_position + 1
        if new_score >= 21:
            wins += ways
        else:
            next_other, next_wins = count_wins(other_position, other_score, new_position, new_score)
            wins += ways * next_wins
            other_wins += ways * next_other
    return wins, other_wins


part_2_res = max(count_wins(start[0], 0, start[1], 0))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
