import sys

file_content = open(sys.argv[1]).read().splitlines()

all_points = [[int(char) for char in line] for line in file_content]
num_rows = len(all_points)
num_columns = len(all_points[0])
visited = set()


def neighbors(row: int, column: int) -> list:
    points = [(row, column - 1), (row, column + 1), (row - 1, column), (row + 1, column)]
    return [(i, j) for i, j in points if 0 <= i < num_rows and 0 <= j < num_columns]


def size_bassin(row: int, column: int) -> int:
    if all_points[row][column] == 9 or (row, column) in visited: return 0
    visited.add((row, column))
    return 1 + sum([size_bassin(i, j) for i, j in neighbors(row, column)])


part_1_res = 0
bassin_sizes = []

for row in range(num_rows):
    for column in range(num_columns):
        current_point = all_points[row][column]
        if all([current_point < all_points[i][j] for i, j in neighbors(row, column)]):
            part_1_res += current_point + 1
            bassin_sizes.append(size_bassin(row, column))

first, second, third = sorted(bassin_sizes)[-3:]
part_2_res = first * second * third


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
