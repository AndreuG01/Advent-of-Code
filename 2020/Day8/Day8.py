import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = []
for line in file_content.splitlines():
    operation, argument = line.split(" ")
    program.append((operation, int(argument)))


def run(program) -> tuple[int, bool]:
    # Returns the accumulator and whether the program reached its end
    acc = 0
    pos = 0
    visited = set()
    while pos < len(program) and pos not in visited:
        visited.add(pos)
        operation, argument = program[pos]
        if operation == "acc":
            acc += argument
        pos += argument if operation == "jmp" else 1
    return acc, pos >= len(program)


part_1_res = run(program)[0]

# Part 2: try swapping each jmp and nop until the program ends
SWAP = {"jmp": "nop", "nop": "jmp"}
for i, (operation, argument) in enumerate(program):
    if operation in SWAP:
        fixed = program.copy()
        fixed[i] = (SWAP[operation], argument)
        acc, finished = run(fixed)
        if finished:
            part_2_res = acc
            break


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
