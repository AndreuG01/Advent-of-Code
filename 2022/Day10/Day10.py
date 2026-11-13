import sys

file_content = open(sys.argv[1]).read().splitlines()

screen = [["."] * 40 for _ in range(6)]

# The screen shows letters 4 wide and 6 tall, with 1 empty column between them
FONT = {
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B",
    ".##.#..##...#...#..#.##.": "C", "#####...###.#...#...####": "E",
    "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L",
    ".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
    "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "####...#..#..#..#...####": "Z",
}


def read_letters() -> str:
    letters = ""
    for start in range(0, 40, 5):
        shape = "".join(["".join(row[start:start + 4]) for row in screen])
        letters += FONT.get(shape, "?")
    return letters


cycles = 0
target_cycles = 20
num_register = 1
part_1_res = 0


def tick():
    global cycles, target_cycles, part_1_res
    cycles += 1
    row = (cycles - 1) // 40 % 6
    column = (cycles - 1) % 40
    if abs(column - num_register) <= 1:
        screen[row][column] = "#"
    if cycles == target_cycles:
        part_1_res += cycles * num_register
        target_cycles += 40


for line in file_content:
    if line.startswith("addx"):
        tick()
        tick()
        num_register += int(line.split(" ")[1])
    else:
        tick()

part_2_res = read_letters()


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
