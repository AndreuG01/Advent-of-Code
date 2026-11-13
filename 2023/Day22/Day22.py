import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

bricks = []
for line in file_content:
    start, end = line.split("~")
    bricks.append([int(num) for num in start.split(",")] + [int(num) for num in end.split(",")])

# Lowest bricks first, so each one falls onto bricks that have already settled
bricks.sort(key=lambda brick: min(brick[2], brick[5]))

# (x, y) -> (height of the highest cube, brick it belongs to)
heights = {}
supported_by = []  # supported_by[i] = bricks that hold brick i
supports = [[] for _ in bricks]  # supports[i] = bricks that brick i holds

for i, (x1, y1, z1, x2, y2, z2) in enumerate(bricks):
    columns = [(x, y) for x in range(min(x1, x2), max(x1, x2) + 1) for y in range(min(y1, y2), max(y1, y2) + 1)]
    floor = max(heights.get(column, (0, None))[0] for column in columns)

    below = set()
    for column in columns:
        height, brick = heights.get(column, (0, None))
        if height == floor and brick is not None:
            below.add(brick)
    supported_by.append(below)
    for brick in below:
        supports[brick].append(i)

    top = floor + abs(z2 - z1) + 1
    for column in columns:
        heights[column] = (top, i)


# A brick is safe if everything it holds has another support
for i in range(len(bricks)):
    if all(len(supported_by[brick]) > 1 for brick in supports[i]):
        part_1_res += 1

# Part 2: bricks are in falling order, so one pass finds everything that falls
for i in range(len(bricks)):
    fallen = {i}
    for j in range(i + 1, len(bricks)):
        if supported_by[j] and supported_by[j] <= fallen:
            fallen.add(j)
    part_2_res += len(fallen) - 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
