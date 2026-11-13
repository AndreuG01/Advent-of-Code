import sys
import re
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# e.g. "#123 @ 3,2: 5x4" -> (123, 3, 2, 5, 4)
claims = [tuple(map(int, re.findall(r"\d+", line))) for line in file_content.splitlines()]

fabric = defaultdict(int)
for _, left, top, width, height in claims:
    for x in range(left, left + width):
        for y in range(top, top + height):
            fabric[(x, y)] += 1

part_1_res = sum(1 for count in fabric.values() if count >= 2)

for claim_id, left, top, width, height in claims:
    if all(fabric[(x, y)] == 1 for x in range(left, left + width) for y in range(top, top + height)):
        part_2_res = claim_id


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
