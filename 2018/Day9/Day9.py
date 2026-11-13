import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# e.g. "10 players; last marble is worth 1618 points"
words = file_content.split(" ")
num_players, last_marble = int(words[0]), int(words[6])


def high_score(num_players: int, last_marble: int) -> int:
    # The current marble is always at the right end of the deque
    circle = deque([0])
    scores = [0] * num_players
    for marble in range(1, last_marble + 1):
        if marble % 23 == 0:
            circle.rotate(7)
            scores[marble % num_players] += marble + circle.pop()
            circle.rotate(-1)
        else:
            circle.rotate(-1)
            circle.append(marble)
    return max(scores)


part_1_res = high_score(num_players, last_marble)
part_2_res = high_score(num_players, last_marble * 100)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
