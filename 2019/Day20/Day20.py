import sys
from collections import deque

# Not stripped: the first lines start with spaces that matter
file_content = open(sys.argv[1]).read().rstrip("\n")

part_1_res = 0
part_2_res = 0

lines = file_content.split("\n")
height = len(lines)
width = max(len(line) for line in lines)
grid = [line.ljust(width) for line in lines]

# labels[name] = the open cells next to that label
labels = {}
for y in range(height):
    for x in range(width):
        if not grid[y][x].isupper():
            continue
        # Each label is read once, from its first letter
        if x + 1 < width and grid[y][x + 1].isupper():
            name = grid[y][x] + grid[y][x + 1]
            cell = (x + 2, y) if x + 2 < width and grid[y][x + 2] == "." else (x - 1, y)
        elif y + 1 < height and grid[y + 1][x].isupper():
            name = grid[y][x] + grid[y + 1][x]
            cell = (x, y + 2) if y + 2 < height and grid[y + 2][x] == "." else (x, y - 1)
        else:
            continue
        labels.setdefault(name, []).append(cell)


def is_outer(cell) -> bool:
    x, y = cell
    return x == 2 or y == 2 or x == width - 3 or y == height - 3


# portals[cell] = (where it leads, how the level changes)
portals = {}
for name, cells in labels.items():
    if len(cells) == 2:
        first, second = cells
        portals[first] = (second, -1 if is_outer(first) else 1)
        portals[second] = (first, -1 if is_outer(second) else 1)

start = labels["AA"][0]
end = labels["ZZ"][0]


def shortest_path(recursive: bool) -> int:
    queue = deque([(start, 0, 0)])
    seen = {(start, 0)}
    while queue:
        cell, level, steps = queue.popleft()
        if cell == end and level == 0:
            return steps
        x, y = cell
        moves = [((nx, ny), level) for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if grid[ny][nx] == "."]
        if cell in portals:
            target, change = portals[cell]
            if not recursive:
                moves.append((target, 0))
            elif 0 <= level + change <= len(portals):
                moves.append((target, level + change))
        for state in moves:
            if state not in seen:
                seen.add(state)
                queue.append((state[0], state[1], steps + 1))
    return 0


part_1_res = shortest_path(False)
part_2_res = shortest_path(True)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
