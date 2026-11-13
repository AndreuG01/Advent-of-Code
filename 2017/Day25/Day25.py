import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

header, *blocks = file_content.split("\n\n")
state = header.splitlines()[0].rstrip(".").split()[-1]
steps = int(header.splitlines()[1].split()[-2])

# rules[state][value] = (value to write, cursor movement, next state)
rules = {}
for block in blocks:
    lines = [line.rstrip(".:").split()[-1] for line in block.splitlines()]
    rules[lines[0]] = [
        (int(lines[2]), 1 if lines[3] == "right" else -1, lines[4]),
        (int(lines[6]), 1 if lines[7] == "right" else -1, lines[8]),
    ]

tape = defaultdict(int)
cursor = 0
for _ in range(steps):
    write, move, next_state = rules[state][tape[cursor]]
    tape[cursor] = write
    cursor += move
    state = next_state

part_1_res = sum(tape.values())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
