import sys
from collections import deque

file_content = open(sys.argv[1]).read().splitlines()

cubes = {tuple(int(num) for num in line.split(",")) for line in file_content}

MOVES = [(1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0), (0, 0, 1), (0, 0, -1)]


def neighbors(cube):
    return [(cube[0] + a, cube[1] + b, cube[2] + c) for a, b, c in MOVES]


part_1_res = sum([1 for cube in cubes for side in neighbors(cube) if side not in cubes])

# Part 2: flood the air from outside the droplet, counting each time the water touches lava
lowest = min([min(cube) for cube in cubes]) - 1
highest = max([max(cube) for cube in cubes]) + 1
part_2_res = 0
start = (lowest, lowest, lowest)
water = {start}
pending = deque([start])
while pending:
    for side in neighbors(pending.popleft()):
        if not all([lowest <= value <= highest for value in side]): continue
        if side in cubes:
            part_2_res += 1
        elif side not in water:
            water.add(side)
            pending.append(side)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
