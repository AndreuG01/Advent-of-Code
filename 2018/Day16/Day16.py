import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

OPERATIONS = {
    "addr": lambda r, a, b: r[a] + r[b],
    "addi": lambda r, a, b: r[a] + b,
    "mulr": lambda r, a, b: r[a] * r[b],
    "muli": lambda r, a, b: r[a] * b,
    "banr": lambda r, a, b: r[a] & r[b],
    "bani": lambda r, a, b: r[a] & b,
    "borr": lambda r, a, b: r[a] | r[b],
    "bori": lambda r, a, b: r[a] | b,
    "setr": lambda r, a, b: r[a],
    "seti": lambda r, a, b: a,
    "gtir": lambda r, a, b: int(a > r[b]),
    "gtri": lambda r, a, b: int(r[a] > b),
    "gtrr": lambda r, a, b: int(r[a] > r[b]),
    "eqir": lambda r, a, b: int(a == r[b]),
    "eqri": lambda r, a, b: int(r[a] == b),
    "eqrr": lambda r, a, b: int(r[a] == r[b]),
}


def run(operation: str, registers: list, a: int, b: int, c: int) -> list:
    result = list(registers)
    result[c] = OPERATIONS[operation](registers, a, b)
    return result


# The samples and the test program are separated by a few empty lines
parts = file_content.split("\n\n\n\n")
samples = parts[0].split("\n\n")
program = parts[1].splitlines() if len(parts) > 1 else []

# possible[opcode] = the operations that fit every sample seen with that opcode
possible = {}
for sample in samples:
    numbers = list(map(int, re.findall(r"\d+", sample)))
    before, instruction, after = numbers[:4], numbers[4:8], numbers[8:]
    opcode, a, b, c = instruction

    matching = {name for name in OPERATIONS if run(name, before, a, b, c) == after}
    if len(matching) >= 3:
        part_1_res += 1
    possible[opcode] = possible.get(opcode, set(OPERATIONS)) & matching

# An opcode with a single option takes that option away from the others
opcodes = {}
while any(len(names) == 1 for names in possible.values()):
    opcode = next(op for op, names in possible.items() if len(names) == 1)
    name = possible.pop(opcode).pop()
    opcodes[opcode] = name
    for names in possible.values():
        names.discard(name)

registers = [0, 0, 0, 0]
for line in program:
    opcode, a, b, c = map(int, line.split(" "))
    registers = run(opcodes[opcode], registers, a, b, c)
part_2_res = registers[0]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
