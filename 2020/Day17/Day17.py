import sys
from collections import Counter
from itertools import product

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def boot(dimensions: int) -> int:
    # Only the active cubes are stored, because the grid is infinite
    active = set()
    for y, line in enumerate(file_content.splitlines()):
        for x, char in enumerate(line):
            if char == "#":
                active.add((x, y) + (0,) * (dimensions - 2))

    offsets = [offset for offset in product([-1, 0, 1], repeat=dimensions) if any(offset)]

    for _ in range(6):
        # Every active cube adds 1 to all its neighbours
        counts = Counter()
        for cube in active:
            for offset in offsets:
                counts[tuple(a + b for a, b in zip(cube, offset))] += 1
        active = {cube for cube, count in counts.items() if count == 3 or (count == 2 and cube in active)}

    return len(active)


part_1_res = boot(3)
part_2_res = boot(4)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
