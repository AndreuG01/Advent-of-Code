import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

steps = int(file_content)

buffer = [0]
position = 0
for value in range(1, 2018):
    position = (position + steps) % len(buffer) + 1
    buffer.insert(position, value)

part_1_res = buffer[(position + 1) % len(buffer)]

# Part 2: 0 never moves from the front, so only inserts at position 1 matter
# and the buffer itself is not needed
position = 0
for value in range(1, 50_000_001):
    position = (position + steps) % value + 1
    if position == 1:
        part_2_res = value


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
