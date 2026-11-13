import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

discs = []
for line in file_content.splitlines():
    # e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
    numbers = [int(number) for number in re.findall(r"\d+", line)]
    discs.append((numbers[1], numbers[3]))


def first_time(discs) -> int:
    time = 0
    step = 1
    for i, (positions, start) in enumerate(discs):
        # The capsule reaches disc i at time + i + 1. Moving by the product of the
        # sizes of the discs already solved keeps those at position 0
        while (start + time + i + 1) % positions != 0:
            time += step
        step *= positions
    return time


part_1_res = first_time(discs)
part_2_res = first_time(discs + [(11, 0)])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
