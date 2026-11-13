import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# Each letter is 6 wide and 10 tall, one row after the other
FONT = {
    "..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#": "A",
    "#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.": "B",
    ".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.": "C",
    "###### #..... #..... #..... #####. #..... #..... #..... #..... ######": "E",
    "###### #..... #..... #..... #####. #..... #..... #..... #..... #.....": "F",
    ".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#": "G",
    "#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#": "H",
    "...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..": "J",
    "#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#": "K",
    "#..... #..... #..... #..... #..... #..... #..... #..... #..... ######": "L",
    "#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#": "N",
    "#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....": "P",
    "#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#": "R",
    "#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#": "X",
    "###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######": "Z",
}

# e.g. "position=< 9,  1> velocity=< 0,  2>"
points = [list(map(int, re.findall(r"-?\d+", line))) for line in file_content.splitlines()]


def height_at(second: int) -> int:
    ys = [y + vy * second for _, y, _, vy in points]
    return max(ys) - min(ys)


# The points come together and then spread again: the message is at the smallest height
second = 0
while height_at(second + 1) < height_at(second):
    second += 1
part_2_res = second

stars = {(x + vx * second, y + vy * second) for x, y, vx, vy in points}
min_x = min(x for x, _ in stars)
max_x = max(x for x, _ in stars)
min_y = min(y for _, y in stars)
max_y = max(y for _, y in stars)

# Letters are 6 wide with 2 columns between them
message = ""
for left in range(min_x, max_x + 1, 8):
    rows = []
    for y in range(min_y, max_y + 1):
        rows.append("".join("#" if (x, y) in stars else "." for x in range(left, left + 6)))
    message += FONT.get(" ".join(rows), "?")
part_1_res = message


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
