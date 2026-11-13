import sys
import heapq
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def edges_from(grid: list[list[str]], start) -> dict:
    # edges[key] = (steps to the key, doors in the way as a bit mask)
    edges = {}
    seen = {start}
    queue = deque([(start[0], start[1], 0, 0)])
    while queue:
        x, y, steps, doors = queue.popleft()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            char = grid[ny][nx]
            if char == "#" or (nx, ny) in seen:
                continue
            seen.add((nx, ny))
            new_doors = doors
            if char.isupper():
                new_doors |= 1 << (ord(char) - ord("A"))
            if char.islower():
                edges[char] = (steps + 1, new_doors)
            queue.append((nx, ny, steps + 1, new_doors))
    return edges


def shortest_path(grid: list[list[str]]) -> int:
    # The robots are named by a digit, the keys by their letter
    edges = {}
    robots = []
    all_keys = 0
    for y, row in enumerate(grid):
        for x, char in enumerate(row):
            if char == "@":
                name = str(len(robots))
                robots.append(name)
                edges[name] = edges_from(grid, (x, y))
            elif char.islower():
                all_keys |= 1 << (ord(char) - ord("a"))
                edges[char] = edges_from(grid, (x, y))

    # Dijkstra over (where every robot is, which keys we have)
    queue = [(0, tuple(robots), 0)]
    best = {(tuple(robots), 0): 0}
    while queue:
        steps, places, keys = heapq.heappop(queue)
        if keys == all_keys:
            return steps
        if steps > best[(places, keys)]:
            continue
        for i, place in enumerate(places):
            for key, (distance, doors) in edges[place].items():
                bit = 1 << (ord(key) - ord("a"))
                if keys & bit or doors & ~keys:
                    continue
                new_places = places[:i] + (key,) + places[i + 1:]
                state = (new_places, keys | bit)
                if steps + distance < best.get(state, float("inf")):
                    best[state] = steps + distance
                    heapq.heappush(queue, (steps + distance, new_places, keys | bit))
    return 0


grid = [list(line) for line in file_content.splitlines()]
part_1_res = shortest_path(grid)

# Part 2 splits the entrance in four, if the 3x3 around it is open
entrances = [(x, y) for y, row in enumerate(grid) for x, char in enumerate(row) if char == "@"]
x, y = entrances[0]
around = [grid[y + dy][x + dx] for dy in (-1, 0, 1) for dx in (-1, 0, 1)]
if len(entrances) == 1 and around.count(".") == 8:
    for dx, dy, char in ((0, 0, "#"), (1, 0, "#"), (-1, 0, "#"), (0, 1, "#"), (0, -1, "#"), (1, 1, "@"), (1, -1, "@"), (-1, 1, "@"), (-1, -1, "@")):
        grid[y + dy][x + dx] = char
    part_2_res = shortest_path(grid)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
