import sys

file_content = open(sys.argv[1]).read().splitlines()


def move_herd(sea_floor: list, herd: str, row_step: int, column_step: int) -> bool:
    # Moves everybody of one herd at once. Returns if anybody moved.
    num_rows = len(sea_floor)
    num_columns = len(sea_floor[0])
    moves = []
    for i in range(num_rows):
        for j in range(num_columns):
            next_row = (i + row_step) % num_rows
            next_column = (j + column_step) % num_columns
            if sea_floor[i][j] == herd and sea_floor[next_row][next_column] == ".":
                moves.append((i, j, next_row, next_column))
    for i, j, next_row, next_column in moves:
        sea_floor[i][j] = "."
        sea_floor[next_row][next_column] = herd
    return len(moves) > 0


sea_floor = [list(line) for line in file_content]

part_1_res = 1
part_2_res = 0  # Day 25 has no puzzle for part 2

while True:
    moved_east = move_herd(sea_floor, ">", 0, 1)
    moved_south = move_herd(sea_floor, "v", 1, 0)
    if not moved_east and not moved_south: break
    part_1_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
