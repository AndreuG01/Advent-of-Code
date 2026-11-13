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


camera = Intcode(program)
camera.run()
view = "".join(chr(value) for value in camera.outputs).strip().splitlines()


def is_scaffold(x: int, y: int) -> bool:
    return 0 <= y < len(view) and 0 <= x < len(view[y]) and view[y][x] != "."


for y in range(len(view)):
    for x in range(len(view[y])):
        neighbours = [(x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
        if all(is_scaffold(*cell) for cell in neighbours):
            part_1_res += x * y


def find_path() -> list[str]:
    # Walk straight for as long as possible, then turn to the only way left
    for row in range(len(view)):
        for column in range(len(view[row])):
            if view[row][column] == "^":
                x, y = column, row
    dx, dy = 0, -1
    path = []
    while True:
        # y grows downwards
        left = (dy, -dx)
        right = (-dy, dx)
        if is_scaffold(x + left[0], y + left[1]):
            turn = "L"
            dx, dy = left
        elif is_scaffold(x + right[0], y + right[1]):
            turn = "R"
            dx, dy = right
        else:
            return path
        steps = 0
        while is_scaffold(x + dx, y + dy):
            x += dx
            y += dy
            steps += 1
        path.append(f"{turn},{steps}")


def compress(path: list[str], position: int, routine: list[str], functions: list[list[str]]):
    # Tries every way of splitting the path in at most 3 functions of 20 characters
    if position == len(path):
        return routine, functions
    if len(routine) == 10:
        return None
    for i, function in enumerate(functions):
        if path[position:position + len(function)] == function:
            found = compress(path, position + len(function), routine + ["ABC"[i]], functions)
            if found:
                return found
    if len(functions) < 3:
        for end in range(position + 1, len(path) + 1):
            function = path[position:end]
            if len(",".join(function)) > 20:
                break
            found = compress(path, end, routine + ["ABC"[len(functions)]], functions + [function])
            if found:
                return found
    return None


routine, functions = compress(find_path(), 0, [], [])
lines = [",".join(routine)] + [",".join(function) for function in functions] + ["n"]

robot = Intcode(program)
robot.memory[0] = 2
robot.inputs.extend(ord(char) for char in "\n".join(lines) + "\n")
robot.run()
part_2_res = robot.outputs[-1]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
