import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

coordinates = [tuple(map(int, line.split(", "))) for line in file_content.splitlines()]

# The example uses a smaller limit than the real input
max_total = 32 if "example" in sys.argv[1] else 10000

min_x = min(x for x, _ in coordinates)
max_x = max(x for x, _ in coordinates)
min_y = min(y for _, y in coordinates)
max_y = max(y for _, y in coordinates)

areas = [0] * len(coordinates)
infinite = set()
for x in range(min_x, max_x + 1):
    for y in range(min_y, max_y + 1):
        distances = [abs(x - cx) + abs(y - cy) for cx, cy in coordinates]
        closest = min(distances)

        if sum(distances) < max_total:
            part_2_res += 1

        if distances.count(closest) == 1:
            owner = distances.index(closest)
            areas[owner] += 1
            # An area that reaches the border keeps growing outside of it
            if x in (min_x, max_x) or y in (min_y, max_y):
                infinite.add(owner)

part_1_res = max(area for i, area in enumerate(areas) if i not in infinite)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
