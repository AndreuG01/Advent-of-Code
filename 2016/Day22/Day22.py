import sys
import re
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# nodes[(x, y)] = (size, used)
nodes = {}
for line in file_content.splitlines():
    if line.startswith("/dev"):
        # e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
        x, y, size, used = [int(number) for number in re.findall(r"\d+", line)[:4]]
        nodes[(x, y)] = (size, used)

for a, (_, used_a) in nodes.items():
    for b, (size_b, used_b) in nodes.items():
        if a != b and used_a != 0 and used_a <= size_b - used_b:
            part_1_res += 1

# Part 2: there's only one empty node, and data can only move into it, so moving
# data is the same as moving the hole. Nodes with more data than the hole's size
# never fit anywhere: they are walls
empty = next(position for position, (_, used) in nodes.items() if used == 0)
hole_size = nodes[empty][0]
goal = (max(x for x, y in nodes if y == 0), 0)

seen = {(empty, goal)}
queue = deque([(empty, goal, 0)])
while queue:
    (x, y), data, steps = queue.popleft()
    if data == (0, 0):
        part_2_res = steps
        break
    for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]:
        if new in nodes and nodes[new][1] <= hole_size:
            # The data of new goes to the hole: if it's the goal data, it moves too
            new_data = (x, y) if new == data else data
            if (new, new_data) not in seen:
                seen.add((new, new_data))
                queue.append((new, new_data, steps + 1))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
