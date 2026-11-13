import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

rocks = set()
lowest = 0
for line in file_content:
    path = [(int(x), int(y)) for x, y in re.findall(r"([0-9]+),([0-9]+)", line)]
    for (x1, y1), (x2, y2) in zip(path, path[1:]):
        for x in range(min(x1, x2), max(x1, x2) + 1):
            for y in range(min(y1, y2), max(y1, y2) + 1):
                rocks.add((x, y))
                lowest = max(lowest, y)

# The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
max_y = lowest + 1


def drop_sand(blocked):
    # Drops one unit of sand from 500,0. Returns where it stops.
    x, y = 500, 0
    while y < max_y:
        if (x, y + 1) not in blocked: y += 1
        elif (x - 1, y + 1) not in blocked: x, y = x - 1, y + 1
        elif (x + 1, y + 1) not in blocked: x, y = x + 1, y + 1
        else: break
    return x, y


# Part 1 ends with the first sand passing every rock
blocked = set(rocks)
part_1_res = 0
while True:
    sand = drop_sand(blocked)
    if sand[1] >= max_y: break
    blocked.add(sand)
    part_1_res += 1

blocked = set(rocks)
part_2_res = 0
while True:
    sand = drop_sand(blocked)
    blocked.add(sand)
    part_2_res += 1
    if sand == (500, 0): break


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
