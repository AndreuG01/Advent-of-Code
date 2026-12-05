import sys
from collections import defaultdict


vals = defaultdict(int)

file_content = open(sys.argv[1]).read().splitlines()

for num in file_content:
    vals[int(num)] += 1

vals_sorted = dict(sorted(vals.items(), key=lambda x: x[1], reverse=True))
values = list(vals_sorted.keys())

part_1_res = values[0] * values[1] * values[2]
part_2_res = values[-1] * values[-2] * values[-3]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
