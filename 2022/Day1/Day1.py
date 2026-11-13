import sys

file_content = open(sys.argv[1]).read().strip()

calories = sorted([sum(int(num) for num in elf.splitlines()) for elf in file_content.split("\n\n")], reverse=True)

part_1_res = calories[0]
part_2_res = sum(calories[:3])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
