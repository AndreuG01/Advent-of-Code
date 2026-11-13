import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

favourite = int(file_content)
# The example walks to another place
target = (7, 4) if "example" in sys.argv[1] else (31, 39)


def is_open(x, y) -> bool:
    number = x * x + 3 * x + 2 * x * y + y + y * y + favourite
    return bin(number).count("1") % 2 == 0


steps = {(1, 1): 0}
queue = deque([(1, 1)])
while queue:
    x, y = queue.popleft()
    if (x, y) == target:
        part_1_res = steps[(x, y)]
    # Stop once the target is found and every place within 50 steps is seen
    if part_1_res != 0 and steps[(x, y)] > 50:
        break
    for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]:
        if new[0] >= 0 and new[1] >= 0 and new not in steps and is_open(*new):
            steps[new] = steps[(x, y)] + 1
            queue.append(new)

part_2_res = sum(1 for distance in steps.values() if distance <= 50)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
