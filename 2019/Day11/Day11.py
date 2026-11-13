import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = [int(value) for value in file_content.split(",")]


class Intcode:
    def __init__(self, program: list[int]):
        self.memory = program.copy()
        self.ip = 0
        self.base = 0
        self.inputs = deque()
        self.outputs = []
        self.halted = False

    def get(self, address: int) -> int:
        return self.memory[address] if address < len(self.memory) else 0

    def set(self, address: int, value: int):
        if address >= len(self.memory):
            self.memory.extend([0] * (address + 1 - len(self.memory)))
        self.memory[address] = value

    def address(self, offset: int) -> int:
        # The digits above the opcode give the mode of each parameter
        mode = self.get(self.ip) // 10 ** (offset + 1) % 10
        if mode == 0:
            return self.get(self.ip + offset)
        if mode == 1:
            return self.ip + offset
        return self.base + self.get(self.ip + offset)

    def run(self):
        # Runs until the program halts, or until it needs an input it doesn't have
        while True:
            opcode = self.get(self.ip) % 100
            if opcode == 99:
                self.halted = True
                return
            if opcode == 3 and not self.inputs:
                return
            if opcode in (1, 2, 7, 8):
                a = self.get(self.address(1))
                b = self.get(self.address(2))
                if opcode == 1:
                    value = a + b
                elif opcode == 2:
                    value = a * b
                elif opcode == 7:
                    value = int(a < b)
                else:
                    value = int(a == b)
                self.set(self.address(3), value)
                self.ip += 4
            elif opcode == 3:
                self.set(self.address(1), self.inputs.popleft())
                self.ip += 2
            elif opcode == 4:
                self.outputs.append(self.get(self.address(1)))
                self.ip += 2
            elif opcode == 5 or opcode == 6:
                condition = self.get(self.address(1)) != 0
                if condition == (opcode == 5):
                    self.ip = self.get(self.address(2))
                else:
                    self.ip += 3
            elif opcode == 9:
                self.base += self.get(self.address(1))
                self.ip += 2


FONT = {
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
    "###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
}


def read_letters(image: list[str]) -> str:
    # Letters are 4 wide and 6 tall, with 1 empty column between them
    letters = ""
    for start in range(0, len(image[0]), 5):
        shape = "".join(row[start:start + 4].ljust(4, ".") for row in image)
        if "#" in shape:
            letters += FONT.get(shape, "?")
    return letters


def paint(start_colour: int) -> dict:
    robot = Intcode(program)
    panels = {(0, 0): start_colour}
    x, y = 0, 0
    dx, dy = 0, -1
    while not robot.halted:
        robot.inputs.append(panels.get((x, y), 0))
        robot.run()
        colour, turn = robot.outputs[-2:]
        panels[(x, y)] = colour
        # y grows downwards
        dx, dy = (-dy, dx) if turn == 1 else (dy, -dx)
        x += dx
        y += dy
    return panels


part_1_res = len(paint(0))

panels = paint(1)
white = [panel for panel, colour in panels.items() if colour == 1]
min_x = min(x for x, _ in white)
min_y = min(y for _, y in white)
max_x = max(x for x, _ in white)
image = []
for y in range(min_y, min_y + 6):
    image.append("".join("#" if panels.get((x, y), 0) == 1 else "." for x in range(min_x, max_x + 1)))
part_2_res = read_letters(image)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
