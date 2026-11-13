import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = [line.split(" ") for line in file_content.splitlines()]


def value(registers, operand) -> int:
    return registers[operand] if operand in registers else int(operand)


def is_add_loop(i) -> bool:
    # "inc x, dec y, jnz y -2" adds y to x one by one
    if i + 2 >= len(program):
        return False
    first, second, third = program[i], program[i + 1], program[i + 2]
    return first[0] == "inc" and second[0] == "dec" and third[0] == "jnz" and third[1] == second[1] and third[2] == "-2"


def run(c) -> int:
    registers = {"a": 0, "b": 0, "c": c, "d": 0}
    i = 0
    while i < len(program):
        if is_add_loop(i):
            target, counter = program[i][1], program[i + 1][1]
            registers[target] += registers[counter]
            registers[counter] = 0
            i += 3
            continue

        instruction = program[i]
        if instruction[0] == "cpy":
            registers[instruction[2]] = value(registers, instruction[1])
        elif instruction[0] == "inc":
            registers[instruction[1]] += 1
        elif instruction[0] == "dec":
            registers[instruction[1]] -= 1
        elif instruction[0] == "jnz" and value(registers, instruction[1]) != 0:
            i += value(registers, instruction[2])
            continue
        i += 1
    return registers["a"]


part_1_res = run(0)
part_2_res = run(1)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
