import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

points = [tuple(map(int, line.split(","))) for line in file_content.splitlines()]


def distance(a: tuple, b: tuple) -> int:
    return sum(abs(x - y) for x, y in zip(a, b))


# Flood fill: every point reached from a new one is in its constellation
visited = set()
for start in range(len(points)):
    if start in visited:
        continue
    part_1_res += 1
    visited.add(start)
    pending = [start]
    while pending:
        curr = pending.pop()
        for other in range(len(points)):
            if other not in visited and distance(points[curr], points[other]) <= 3:
                visited.add(other)
                pending.append(other)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
