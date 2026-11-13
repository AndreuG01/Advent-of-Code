import sys
from collections import deque
import re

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


# Taking any of these ends the game
dangerous = {"infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"}
opposite = {"north": "south", "south": "north", "east": "west", "west": "east"}

droid = Intcode(program)


def send(command: str = "") -> str:
    if command:
        droid.inputs.extend(ord(char) for char in command + "\n")
    droid.run()
    text = "".join(chr(value) for value in droid.outputs)
    droid.outputs = []
    return text


def parse_room(text: str) -> tuple:
    name = re.findall(r"== (.+) ==", text)[-1]
    doors = []
    items = []
    section = doors
    for line in text.splitlines():
        if line == "Doors here lead:":
            section = doors
        elif line == "Items here:":
            section = items
        elif line.startswith("- "):
            section.append(line[2:])
    return name, doors, items


visited = set()
carried = []
checkpoint_path = []
floor_direction = ""


def explore(text: str, path: list[str]):
    # Walks every room picking up everything safe, and comes back
    global checkpoint_path, floor_direction
    name, doors, items = parse_room(text)
    visited.add(name)
    for item in items:
        if item not in dangerous:
            send(f"take {item}")
            carried.append(item)
    if name == "Security Checkpoint":
        # The only door that isn't the way back goes to the floor that weighs us
        checkpoint_path = path.copy()
        floor_direction = next(door for door in doors if door != opposite[path[-1]])
        return
    for door in doors:
        if path and door == opposite[path[-1]]:
            continue
        next_room = send(door)
        if parse_room(next_room)[0] not in visited:
            explore(next_room, path + [door])
        send(opposite[door])


explore(send(), [])
for direction in checkpoint_path:
    send(direction)

# Try every combination of items on the floor
for item in carried:
    send(f"drop {item}")
holding = set()
for combination in range(1 << len(carried)):
    wanted = {item for i, item in enumerate(carried) if combination >> i & 1}
    for item in holding - wanted:
        send(f"drop {item}")
    for item in wanted - holding:
        send(f"take {item}")
    holding = wanted
    answer = re.findall(r"typing (\d+)", send(floor_direction))
    if answer:
        part_1_res = int(answer[0])
        break

# Part 2 has no puzzle: its star only needs the other 49 stars
part_2_res = "Merry Christmas"


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
