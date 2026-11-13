import sys
from collections import Counter

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# Hexagons fit in a normal grid if ne and sw are diagonals of it
DIRECTIONS = {"e": (1, 0), "w": (-1, 0), "ne": (1, -1), "nw": (0, -1), "se": (0, 1), "sw": (-1, 1)}


def find_tile(line: str) -> tuple[int, int]:
    x, y = 0, 0
    i = 0
    while i < len(line):
        # n and s always go with the next letter
        step = line[i:i + 2] if line[i] in "ns" else line[i]
        x += DIRECTIONS[step][0]
        y += DIRECTIONS[step][1]
        i += len(step)
    return x, y


black = set()
for line in file_content.splitlines():
    black ^= {find_tile(line)}  # flips the tile

part_1_res = len(black)

# Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
for _ in range(100):
    counts = Counter()
    for x, y in black:
        for d_x, d_y in DIRECTIONS.values():
            counts[(x + d_x, y + d_y)] += 1
    black = {tile for tile, count in counts.items() if count == 2 or (count == 1 and tile in black)}

part_2_res = len(black)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
