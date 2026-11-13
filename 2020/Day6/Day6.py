import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

for group in file_content.split("\n\n"):
    people = [set(person) for person in group.splitlines()]
    part_1_res += len(set.union(*people))
    part_2_res += len(set.intersection(*people))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
