import sys
from collections import Counter

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

box_ids = file_content.splitlines()

twos = 0
threes = 0
for box_id in box_ids:
    counts = Counter(box_id).values()
    twos += 2 in counts
    threes += 3 in counts
part_1_res = twos * threes


def common_letters(a: str, b: str) -> str:
    return "".join(x for x, y in zip(a, b) if x == y)


# Two ids that differ in exactly one position
for i in range(len(box_ids)):
    for j in range(i + 1, len(box_ids)):
        common = common_letters(box_ids[i], box_ids[j])
        if len(common) == len(box_ids[i]) - 1 and not part_2_res:
            part_2_res = common


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
