import sys
from collections import deque

grid = open(sys.argv[1]).read().splitlines()
rows = len(grid)
columns = len(grid[0])


def height(char: str) -> int:
    if char == "S": return ord("a")
    if char == "E": return ord("z")
    return ord(char)


def shortest_path(start, goals) -> int:
    # Breadth first search. It goes backwards from the end, so both parts can start from E:
    # going from a to b backwards is a forwards step from b to a
    visited = {start}
    queue = deque([(start, 0)])
    while queue:
        (i, j), cost = queue.popleft()
        if (i, j) in goals:
            return cost
        for x, y in [(i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)]:
            if 0 <= x < rows and 0 <= y < columns and (x, y) not in visited:
                if height(grid[i][j]) <= height(grid[x][y]) + 1:
                    visited.add((x, y))
                    queue.append(((x, y), cost + 1))
    return -1


start = end = None
lowest = set()
for i in range(rows):
    for j in range(columns):
        if grid[i][j] == "S": start = (i, j)
        if grid[i][j] == "E": end = (i, j)
        if height(grid[i][j]) == ord("a"): lowest.add((i, j))

part_1_res = shortest_path(end, {start})
part_2_res = shortest_path(end, lowest)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
