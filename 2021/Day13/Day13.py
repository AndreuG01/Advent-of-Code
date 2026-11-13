import sys

file_content = open(sys.argv[1]).read().splitlines()

FONT = {
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J", "#..##.#.##..#.#.#.#.#..#": "K",
    "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
    "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S", "#..##..##..##..##..#.##.": "U",
    "####...#..#..#..#...####": "Z",
}


def fold_matrix(matrix: list, axis: str, fold_coordinate: int):
    biggest_row = len(matrix)
    biggest_column = len(matrix[0])
    if axis == "y":
        # Horizontal fold
        corresponding_row = fold_coordinate - 1
        for row in range(fold_coordinate + 1, biggest_row):
            for column in range(biggest_column):
                if matrix[row][column] == 1: matrix[corresponding_row][column] = 1
            corresponding_row -= 1
        for row in range(fold_coordinate, biggest_row):
            matrix[row] = [0] * biggest_column
    else:
        # Vertical fold
        for row in range(biggest_row):
            corresponding_column = fold_coordinate - 1
            for column in range(fold_coordinate + 1, biggest_column):
                if matrix[row][column] == 1: matrix[row][corresponding_column] = 1
                corresponding_column -= 1
            for column in range(fold_coordinate, biggest_column):
                matrix[row][column] = 0


def read_letters(matrix: list) -> str:
    # The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
    letters = ""
    for start in range(0, len(matrix[0]) - 3, 5):
        shape = "".join(["#" if matrix[row][column] == 1 else "." for row in range(6) for column in range(start, start + 4)])
        if "#" in shape:
            letters += FONT.get(shape, "?")
    return letters


# A white line separates the coordinates and the fold instructions
separator = file_content.index("")
all_points = [[int(num) for num in line.split(",")] for line in file_content[:separator]]
fold_points = [line.split(" ")[-1].split("=") for line in file_content[separator + 1:]]

biggest_column = max([column for column, _ in all_points])
biggest_row = max([row for _, row in all_points])

matrix = [[0] * (biggest_column + 1) for _ in range(biggest_row + 1)]
for column, row in all_points:
    matrix[row][column] = 1

for i, (axis, value) in enumerate(fold_points):
    fold_matrix(matrix, axis, int(value))
    if i == 0:
        part_1_res = sum([sum(row) for row in matrix])

part_2_res = read_letters(matrix)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
