import sys

file_content = open(sys.argv[1]).read().splitlines()

SIZE_MATRIX = 10


def flash(values: list, flashed: list, row: int, column: int, flashes: int) -> int:
    if 0 <= row < SIZE_MATRIX and 0 <= column < SIZE_MATRIX:
        values[row][column] += 1
        if flashed[row][column]:
            values[row][column] = 0
            return flashes
        if values[row][column] > 9:
            flashed[row][column] = True
            flashes += 1
            for i in [row + 1, row - 1, row]:
                for j in [column, column + 1, column - 1]:
                    if i != row or j != column:
                        flashes = flash(values, flashed, i, j, flashes)
            values[row][column] = 0
    return flashes


def step(values: list) -> int:
    flashed = [[False] * SIZE_MATRIX for _ in range(SIZE_MATRIX)]
    flashes = 0
    # First, we increase the energy value by 1
    for row in range(SIZE_MATRIX):
        for column in range(SIZE_MATRIX):
            values[row][column] += 1
    # We look for flashed octopus
    for row in range(SIZE_MATRIX):
        for column in range(SIZE_MATRIX):
            if values[row][column] > 9:
                flashes += flash(values, flashed, row, column, 0)
    return flashes


values = [[int(char) for char in line] for line in file_content]

part_1_res = 0
part_2_res = 0

# All the octopuses are at 0 when they flash at the same time
while any([value != 0 for row in values for value in row]):
    flashes = step(values)
    part_2_res += 1
    if part_2_res <= 100:
        part_1_res += flashes


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
