import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# Axial coordinates for a hex grid
moves = {"n": (0, -1), "ne": (1, -1), "se": (1, 0), "s": (0, 1), "sw": (-1, 1), "nw": (-1, 0)}


def distance(q: int, r: int) -> int:
    return (abs(q) + abs(r) + abs(q + r)) // 2


q = 0
r = 0
for step in file_content.split(","):
    dq, dr = moves[step]
    q += dq
    r += dr
    part_2_res = max(part_2_res, distance(q, r))

part_1_res = distance(q, r)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
