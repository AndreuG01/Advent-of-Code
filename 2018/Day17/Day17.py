import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# "#" clay, "|" water passing through, "~" water at rest
ground = {}
for line in file_content.splitlines():
    first, low, high = map(int, re.findall(r"\d+", line))
    for other in range(low, high + 1):
        if line[0] == "x":
            ground[(first, other)] = "#"
        else:
            ground[(other, first)] = "#"

min_y = min(y for _, y in ground)
max_y = max(y for _, y in ground)


def solid(x: int, y: int) -> bool:
    return ground.get((x, y)) in ("#", "~")


def spread(x: int, y: int, step: int) -> tuple:
    # Walk sideways on top of something solid.
    # Returns the last x reached and whether a wall stopped the water
    while True:
        if ground.get((x + step, y)) == "#":
            return x, True
        x += step
        if not solid(x, y + 1):
            return x, False


sources = [(500, 0)]
while sources:
    x, y = sources.pop()

    # Fall until landing on something, or leaving the map
    while y < max_y and not solid(x, y + 1) and ground.get((x, y + 1)) != "|":
        y += 1
        ground[(x, y)] = "|"
    if y >= max_y or ground.get((x, y + 1)) == "|":
        continue

    # Fill row by row until the water finds a way out
    while True:
        left, left_wall = spread(x, y, -1)
        right, right_wall = spread(x, y, 1)
        fill = "~" if left_wall and right_wall else "|"
        for column in range(left, right + 1):
            ground[(column, y)] = fill
        if fill == "|":
            break
        y -= 1

    if not left_wall:
        sources.append((left, y))
    if not right_wall:
        sources.append((right, y))

for (_, y), cell in ground.items():
    if min_y <= y <= max_y:
        part_1_res += cell in ("|", "~")
        part_2_res += cell == "~"


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
