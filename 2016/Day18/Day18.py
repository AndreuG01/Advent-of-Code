import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

width = len(file_content)
mask = (1 << width) - 1


def safe_tiles(num_rows) -> int:
    # Each row is a number with a 1 on every trap. All four rules of the puzzle
    # say the same: a tile is a trap when its left and right tiles differ
    row = int(file_content.replace(".", "0").replace("^", "1"), 2)
    safe = 0
    for _ in range(num_rows):
        safe += width - bin(row).count("1")
        row = ((row << 1) ^ (row >> 1)) & mask
    return safe


# The example has fewer rows
part_1_res = safe_tiles(10 if "example" in sys.argv[1] else 40)
part_2_res = safe_tiles(400000)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
