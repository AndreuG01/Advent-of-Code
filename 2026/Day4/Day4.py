import sys

file_content = open(sys.argv[1]).read().splitlines()


part_1_res = 0
part_2_res = 0


def repeats_every(line, length) -> bool:
    # The printer repeats the instructions, so instruction i prints positions
    # i, i + length, i + 2 * length... and all the legible colours there must match
    for i in range(length):
        colours = set(line[i::length]) - {"?"}
        if len(colours) > 1: return False
    return True


for line in file_content:
    # The fewest instructions is the shortest length the barcode repeats with
    length = 1
    while not repeats_every(line, length):
        length += 1
    part_1_res += length


# Part 2: the whole document is a single barcode, without the newlines
barcode = "".join(file_content)
part_2_res = 1
while not repeats_every(barcode, part_2_res):
    part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
