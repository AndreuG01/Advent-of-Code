import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

banks = [int(value) for value in file_content.split()]

# seen[configuration] = cycle in which it first appeared
seen = {}
while tuple(banks) not in seen:
    seen[tuple(banks)] = part_1_res
    blocks = max(banks)
    position = banks.index(blocks)  # index() returns the lowest bank on ties
    banks[position] = 0
    for _ in range(blocks):
        position = (position + 1) % len(banks)
        banks[position] += 1
    part_1_res += 1

part_2_res = part_1_res - seen[tuple(banks)]

print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
