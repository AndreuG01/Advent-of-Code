import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

bugs = set()
for y, line in enumerate(file_content.splitlines()):
    for x, char in enumerate(line):
        if char == "#":
            bugs.add((x, y, 0))


def flat_neighbours(x: int, y: int, level: int) -> list:
    cells = [(x + 1, y, level), (x - 1, y, level), (x, y + 1, level), (x, y - 1, level)]
    return [cell for cell in cells if 0 <= cell[0] < 5 and 0 <= cell[1] < 5]


def recursive_neighbours(x: int, y: int, level: int) -> list:
    cells = []
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        nx, ny = x + dx, y + dy
        if nx < 0 or nx > 4 or ny < 0 or ny > 4:
            # Out of this grid: the tile next to the centre, one level up
            cells.append((2 + dx, 2 + dy, level - 1))
        elif (nx, ny) == (2, 2):
            # Into the centre: the whole facing edge, one level down
            for i in range(5):
                if dx != 0:
                    cells.append((0 if dx == 1 else 4, i, level + 1))
                else:
                    cells.append((i, 0 if dy == 1 else 4, level + 1))
        else:
            cells.append((nx, ny, level))
    return cells


def step(bugs: set, neighbours) -> set:
    counts = {}
    for bug in bugs:
        for cell in neighbours(*bug):
            counts[cell] = counts.get(cell, 0) + 1
    new_bugs = set()
    for cell, count in counts.items():
        if count == 1 or (count == 2 and cell not in bugs):
            new_bugs.add(cell)
    return new_bugs


def biodiversity(bugs: set) -> int:
    return sum(2 ** (y * 5 + x) for x, y, _ in bugs)


seen = set()
state = bugs
while biodiversity(state) not in seen:
    seen.add(biodiversity(state))
    state = step(state, flat_neighbours)
part_1_res = biodiversity(state)

state = {bug for bug in bugs if bug[:2] != (2, 2)}
for _ in range(200):
    state = step(state, recursive_neighbours)
part_2_res = len(state)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
