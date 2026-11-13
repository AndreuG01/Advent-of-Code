import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

graph = {}
for line in file_content:
    name, others = line.split(": ")
    for other in others.split(" "):
        graph.setdefault(name, set()).add(other)
        graph.setdefault(other, set()).add(name)


def find_path(source, target, used):
    # Shortest path that respects the wires already used in that direction
    previous = {source: None}
    queue = deque([source])
    while queue:
        curr = queue.popleft()
        if curr == target:
            break
        for neighbour in sorted(graph[curr]):
            if neighbour not in previous and (curr, neighbour) not in used:
                previous[neighbour] = curr
                queue.append(neighbour)
    return previous


def group_size(source, target):
    # Maximum flow with wires of capacity 1. If only 3 paths exist, source and
    # target are on different sides of the cut, and the last search can only
    # see the group of the source
    used = set()
    for _ in range(3):
        previous = find_path(source, target, used)
        curr = target
        while previous[curr] is not None:
            before = previous[curr]
            if (curr, before) in used:
                used.remove((curr, before))  # Going back cancels the flow
            else:
                used.add((before, curr))
            curr = before

    reached = find_path(source, target, used)
    return None if target in reached else len(reached)


names = sorted(graph)
for target in names[1:]:
    size = group_size(names[0], target)
    if size is not None:
        part_1_res = size * (len(names) - size)
        break


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
