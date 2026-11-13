import sys

# No strip() here: the spaces at the start of the first line matter
file_content = open(sys.argv[1]).read()

part_1_res = 0
part_2_res = 0

diagram = file_content.splitlines()


def tile(row: int, col: int) -> str:
    if 0 <= row < len(diagram) and 0 <= col < len(diagram[row]):
        return diagram[row][col]
    return " "


row = 0
col = diagram[0].index("|")
d_row = 1
d_col = 0
letters = []
while tile(row, col) != " ":
    current = tile(row, col)
    if current.isalpha():
        letters.append(current)
    elif current == "+":
        # Turn left or right, whichever side has a line
        if tile(row + d_col, col + d_row) != " ":
            d_row, d_col = d_col, d_row
        else:
            d_row, d_col = -d_col, -d_row
    row += d_row
    col += d_col
    part_2_res += 1

part_1_res = "".join(letters)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
