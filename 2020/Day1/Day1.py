import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

entries = [int(line) for line in file_content.splitlines()]
seen = set(entries)

# For each entry, the one that completes 2020 is known: just check if it exists
for i, a in enumerate(entries):
    if 2020 - a in seen:
        part_1_res = a * (2020 - a)
    for b in entries[i + 1:]:
        if 2020 - a - b in seen:
            part_2_res = a * b * (2020 - a - b)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
