import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = [int(value) for value in file_content.split(",")]


def run(memory: list[int]) -> int:
    ip = 0
    while memory[ip] != 99:
        opcode, a, b, target = memory[ip:ip + 4]
        if opcode == 1:
            memory[target] = memory[a] + memory[b]
        else:
            memory[target] = memory[a] * memory[b]
        ip += 4
    return memory[0]


def run_with(noun: int, verb: int) -> int:
    memory = program.copy()
    memory[1] = noun
    memory[2] = verb
    return run(memory)


# The example is too short for the noun and verb of the puzzle: it runs as it is
if len(program) <= 12:
    part_1_res = run(program.copy())
else:
    part_1_res = run_with(12, 2)

    for noun in range(100):
        for verb in range(100):
            if run_with(noun, verb) == 19690720:
                part_2_res = 100 * noun + verb


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
