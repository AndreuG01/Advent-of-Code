import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

moves = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}

square_keypad = [
    "123",
    "456",
    "789",
]

diamond_keypad = [
    "  1  ",
    " 234 ",
    "56789",
    " ABC ",
    "  D  ",
]


def is_key(keypad, row, col) -> bool:
    return 0 <= row < len(keypad) and 0 <= col < len(keypad[row]) and keypad[row][col] != " "


def bathroom_code(keypad) -> str:
    # Both keypads start on the 5
    row = next(i for i, line in enumerate(keypad) if "5" in line)
    col = keypad[row].index("5")

    code = ""
    for line in file_content.splitlines():
        for move in line:
            new_row, new_col = row + moves[move][0], col + moves[move][1]
            if is_key(keypad, new_row, new_col):  # moves off the keypad are ignored
                row, col = new_row, new_col
        code += keypad[row][col]
    return code


part_1_res = bathroom_code(square_keypad)
part_2_res = bathroom_code(diamond_keypad)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
