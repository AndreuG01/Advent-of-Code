import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

part_1_res = 0
part_2_res = 0

for line in file_content:
    a1, a2, b1, b2 = [int(num) for num in re.findall(r"[0-9]+", line)]
    if (b1 >= a1 and b2 <= a2) or (a1 >= b1 and a2 <= b2):
        part_1_res += 1
    if not (a2 < b1 or a1 > b2):
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
