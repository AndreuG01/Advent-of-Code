import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

sensors = []
for line in file_content:
    x, y, bx, by = [int(num) for num in re.findall(r"-?[0-9]+", line)]
    sensors.append((x, y, bx, by, abs(x - bx) + abs(y - by)))

is_example = "example" in sys.argv[1]
target_y = 10 if is_example else 2000000
limit = 20 if is_example else 4000000


def covered(x: int, y: int) -> bool:
    return any([abs(sx - x) + abs(sy - y) <= radius for sx, sy, _, _, radius in sensors])


# Part 1: join the ranges each sensor covers in the row
ranges = []
for x, y, _, _, radius in sensors:
    reach = radius - abs(y - target_y)
    if reach >= 0:
        ranges.append((x - reach, x + reach))

part_1_res = 0
covered_to = float("-inf")
for start, end in sorted(ranges):
    start = max(start, covered_to + 1)
    if start <= end:
        part_1_res += end - start + 1
        covered_to = end
part_1_res -= len({bx for _, _, bx, by, _ in sensors if by == target_y})

# Part 2: there is only one free spot, so it touches the outside edge of several sensors.
# Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
rising = []
falling = []
for x, y, _, _, radius in sensors:
    edge = radius + 1
    rising += [y - x + edge, y - x - edge]
    falling += [y + x + edge, y + x - edge]

part_2_res = 0
for a in rising:
    for b in falling:
        if (b - a) % 2 != 0: continue
        x = (b - a) // 2
        y = (a + b) // 2
        if 0 <= x <= limit and 0 <= y <= limit and not covered(x, y):
            part_2_res = x * 4000000 + y


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
