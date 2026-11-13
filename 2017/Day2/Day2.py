import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

for line in file_content.splitlines():
    row = [int(value) for value in line.split()]
    part_1_res += max(row) - min(row)
    for a in row:
        for b in row:
            if a != b and a % b == 0:
                part_2_res += a // b


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
