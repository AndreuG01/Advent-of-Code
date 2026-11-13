import sys
from collections import Counter

file_content = open(sys.argv[1]).read().strip()

part_1_res = ""
part_2_res = ""

for column in zip(*file_content.splitlines()):
    counts = Counter(column).most_common()
    part_1_res += counts[0][0]
    part_2_res += counts[-1][0]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
