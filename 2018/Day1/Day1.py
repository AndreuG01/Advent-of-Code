import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

changes = [int(line) for line in file_content.splitlines()]

part_1_res = sum(changes)

# Keep going through the list until a frequency appears for the second time
frequency = 0
seen = {0}
found = False
while not found:
    for change in changes:
        frequency += change
        if frequency in seen:
            part_2_res = frequency
            found = True
            break
        seen.add(frequency)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
