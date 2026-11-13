import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

serial = int(file_content)
SIZE = 300


def power_level(x: int, y: int) -> int:
    rack_id = x + 10
    power = (rack_id * y + serial) * rack_id
    return (power // 100) % 10 - 5


# sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
# total of any square takes four lookups
sums = [[0] * (SIZE + 1) for _ in range(SIZE + 1)]
for y in range(1, SIZE + 1):
    for x in range(1, SIZE + 1):
        sums[y][x] = power_level(x, y) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1]


def best_square(size: int) -> tuple:
    best = (-10**9, 0, 0)
    for y in range(1, SIZE - size + 2):
        for x in range(1, SIZE - size + 2):
            total = sums[y + size - 1][x + size - 1] - sums[y - 1][x + size - 1] - sums[y + size - 1][x - 1] + sums[y - 1][x - 1]
            if total > best[0]:
                best = (total, x, y)
    return best


_, x, y = best_square(3)
part_1_res = f"{x},{y}"

best_total = -10**9
for size in range(1, SIZE + 1):
    total, x, y = best_square(size)
    if total > best_total:
        best_total = total
        part_2_res = f"{x},{y},{size}"


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
