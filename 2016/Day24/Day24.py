import sys
from collections import deque
from itertools import permutations

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

grid = file_content.splitlines()
locations = {}
for y, line in enumerate(grid):
    for x, char in enumerate(line):
        if char.isdigit():
            locations[char] = (x, y)


def distances_from(start) -> dict:
    steps = {start: 0}
    queue = deque([start])
    while queue:
        x, y = queue.popleft()
        for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]:
            if grid[new[1]][new[0]] != "#" and new not in steps:
                steps[new] = steps[(x, y)] + 1
                queue.append(new)
    return steps


# Walk the maze once per location, and the rest is the travelling salesman
# problem with only a few places
distances = {}
for name, position in locations.items():
    steps = distances_from(position)
    for other, other_position in locations.items():
        distances[(name, other)] = steps[other_position]

routes_1 = []
routes_2 = []
for order in permutations(sorted(set(locations) - {"0"})):
    route = ["0", *order]
    length = sum(distances[(route[i], route[i + 1])] for i in range(len(route) - 1))
    routes_1.append(length)
    routes_2.append(length + distances[(route[-1], "0")])

part_1_res = min(routes_1)
part_2_res = min(routes_2)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
