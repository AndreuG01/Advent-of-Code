import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

target = int(file_content)

# Square n is the last one of ring r when n = (2r + 1)^2
ring = 0
while (2 * ring + 1) ** 2 < target:
    ring += 1

if ring > 0:
    # Within a ring, the distance to the middle of a side repeats every 2r squares
    side = 2 * ring
    offset = (target - (2 * ring - 1) ** 2 - ring) % side
    part_1_res = ring + min(offset, side - offset)

# Walk the spiral: the side length grows by one every two turns
values = {(0, 0): 1}
x, y = 0, 0
dx, dy = 1, 0
side = 1
while part_2_res <= target:
    for _ in range(2):
        for _ in range(side):
            x += dx
            y += dy
            values[(x, y)] = sum(
                values.get((x + i, y + j), 0) for i in (-1, 0, 1) for j in (-1, 0, 1)
            )
            if values[(x, y)] > target and part_2_res <= target:
                part_2_res = values[(x, y)]
        dx, dy = -dy, dx
    side += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
