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


moves = {1: (0, -1), 2: (0, 1), 3: (-1, 0), 4: (1, 0)}
opposite = {1: 2, 2: 1, 3: 4, 4: 3}

droid = Intcode(program)
open_cells = {(0, 0)}
oxygen = None


def send(command: int) -> int:
    droid.inputs.append(command)
    droid.run()
    return droid.outputs[-1]


def explore(x: int, y: int):
    # Depth first, walking back after every open cell, to know the whole map
    global oxygen
    for command, (dx, dy) in moves.items():
        cell = (x + dx, y + dy)
        if cell in open_cells:
            continue
        status = send(command)
        if status == 0:
            continue
        open_cells.add(cell)
        if status == 2:
            oxygen = cell
        explore(*cell)
        send(opposite[command])


def distances_from(start) -> dict:
    distances = {start: 0}
    queue = deque([start])
    while queue:
        x, y = queue.popleft()
        for dx, dy in moves.values():
            cell = (x + dx, y + dy)
            if cell in open_cells and cell not in distances:
                distances[cell] = distances[(x, y)] + 1
                queue.append(cell)
    return distances


explore(0, 0)
part_1_res = distances_from((0, 0))[oxygen]
part_2_res = max(distances_from(oxygen).values())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
