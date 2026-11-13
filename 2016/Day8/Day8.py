import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = ""

# The example uses a smaller screen
width, height = (7, 3) if "example" in sys.argv[1] else (50, 6)
screen = [[False] * width for _ in range(height)]


def rect(wide, tall):
    for row in range(tall):
        for col in range(wide):
            screen[row][col] = True


def rotate_row(row, by):
    screen[row] = [screen[row][(col - by) % width] for col in range(width)]


def rotate_column(col, by):
    column = [screen[row][col] for row in range(height)]
    for row in range(height):
        screen[row][col] = column[(row - by) % height]


for line in file_content.splitlines():
    words = line.split(" ")
    if words[0] == "rect":
        # e.g. "rect 3x2"
        wide, tall = words[1].split("x")
        rect(int(wide), int(tall))
    elif words[1] == "row":
        # e.g. "rotate row y=0 by 4"
        rotate_row(int(words[2][2:]), int(words[4]))
    else:
        # e.g. "rotate column x=1 by 1"
        rotate_column(int(words[2][2:]), int(words[4]))

part_1_res = sum(sum(row) for row in screen)

# Part 2: the screen shows letters 5 columns wide, the last one usually empty
font = {
    ".##..#..#.#..#.####.#..#.#..#.": "A",
    "###..#..#.###..#..#.#..#.###..": "B",
    ".##..#..#.#....#....#..#..##..": "C",
    "####.#....###..#....#....####.": "E",
    "####.#....###..#....#....#....": "F",
    ".##..#..#.#....#.##.#..#..###.": "G",
    "#..#.#..#.####.#..#.#..#.#..#.": "H",
    ".###...#....#....#....#...###.": "I",
    "..##....#....#....#.#..#..##..": "J",
    "#..#.#.#..##...#.#..#.#..#..#.": "K",
    "#....#....#....#....#....####.": "L",
    ".##..#..#.#..#.#..#.#..#..##..": "O",
    "###..#..#.#..#.###..#....#....": "P",
    "###..#..#.#..#.###..#.#..#..#.": "R",
    ".###.#....#.....##.....#.###..": "S",
    "#..#.#..#.#..#.#..#.#..#..##..": "U",
    "#...##...#.#.#...#....#....#..": "Y",
    "####....#...#...#...#....####.": "Z",
}

for start in range(0, width - 4, 5):
    shape = ""
    for row in range(height):
        for col in range(start, start + 5):
            shape += "#" if screen[row][col] else "."
    part_2_res += font.get(shape, "?")


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
