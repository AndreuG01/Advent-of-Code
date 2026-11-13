import sys
import re
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# The timestamps sort as plain text, so sorting the lines puts them in order
# asleep[guard][minute] = how many days the guard slept during that minute
asleep = defaultdict(lambda: [0] * 60)
guard = 0
fell_asleep = 0
for line in sorted(file_content.splitlines()):
    minute = int(line[15:17])
    if "Guard" in line:
        guard = int(re.search(r"#(\d+)", line).group(1))
    elif "falls asleep" in line:
        fell_asleep = minute
    else:
        for m in range(fell_asleep, minute):
            asleep[guard][m] += 1

# Strategy 1: the guard who sleeps the most, and their favourite minute
sleepiest = max(asleep, key=lambda g: sum(asleep[g]))
part_1_res = sleepiest * asleep[sleepiest].index(max(asleep[sleepiest]))

# Strategy 2: the guard who sleeps the most on the same minute
steadiest = max(asleep, key=lambda g: max(asleep[g]))
part_2_res = steadiest * asleep[steadiest].index(max(asleep[steadiest]))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
