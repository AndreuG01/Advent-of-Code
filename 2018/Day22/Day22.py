import sys
import re
import heapq

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

depth, target_x, target_y = map(int, re.findall(r"\d+", file_content))

ROCKY, WET, NARROW = 0, 1, 2
# Each region type forbids the tool with its same number
NEITHER, TORCH, GEAR = 0, 1, 2

erosion_levels = {}


def erosion(x: int, y: int) -> int:
    if (x, y) not in erosion_levels:
        if (x, y) == (0, 0) or (x, y) == (target_x, target_y):
            geologic = 0
        elif y == 0:
            geologic = x * 16807
        elif x == 0:
            geologic = y * 48271
        else:
            geologic = erosion(x - 1, y) * erosion(x, y - 1)
        erosion_levels[(x, y)] = (geologic + depth) % 20183
    return erosion_levels[(x, y)]


def region(x: int, y: int) -> int:
    return erosion(x, y) % 3


# Build the map row by row, so the recursion above stays shallow
for y in range(target_y + 1):
    for x in range(target_x + 1):
        part_1_res += region(x, y)

# Dijkstra over (x, y, tool)
start = (0, 0, TORCH)
times = {start: 0}
queue = [(0, start)]
while queue:
    time, state = heapq.heappop(queue)
    if state == (target_x, target_y, TORCH):
        part_2_res = time
        break
    if time > times[state]:
        continue

    x, y, tool = state
    moves = []
    # Change to the other tool allowed here
    other_tool = 3 - region(x, y) - tool
    moves.append((time + 7, (x, y, other_tool)))

    for nx, ny in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]:
        if nx >= 0 and ny >= 0 and region(nx, ny) != tool:
            moves.append((time + 1, (nx, ny, tool)))

    for new_time, new_state in moves:
        if new_time < times.get(new_state, new_time + 1):
            times[new_state] = new_time
            heapq.heappush(queue, (new_time, new_state))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
