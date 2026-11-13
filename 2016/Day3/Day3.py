import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def is_triangle(sides) -> bool:
    a, b, c = sorted(sides)
    return a + b > c


rows = [[int(side) for side in line.split()] for line in file_content.splitlines()]

part_1_res = sum(is_triangle(row) for row in rows)

# Part 2: every three rows hold three triangles, one per column
for i in range(0, len(rows) - 2, 3):
    for col in range(3):
        part_2_res += is_triangle([rows[i][col], rows[i + 1][col], rows[i + 2][col]])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
