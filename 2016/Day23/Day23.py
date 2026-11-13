import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def value(registers, operand) -> int:
    return registers[operand] if operand in registers else int(operand)


def is_add_loop(program, i) -> bool:
    # "inc x, dec y, jnz y -2" adds y to x one by one
    if i + 2 >= len(program):
        return False
    first, second, third = program[i], program[i + 1], program[i + 2]
    return first[0] == "inc" and second[0] == "dec" and third[0] == "jnz" and third[1] == second[1] and third[2] == "-2"


def is_multiply_loop(program, i) -> bool:
    # "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
    if i + 5 >= len(program):
        return False
    names = [instruction[0] for instruction in program[i : i + 6]]
    if names != ["cpy", "inc", "dec", "jnz", "dec", "jnz"]:
        return False
    copy, _, inner, inner_jump, outer, outer_jump = program[i : i + 6]
    return (
        copy[2] == inner[1] == inner_jump[1]
        and inner_jump[2] == "-2"
        and outer[1] == outer_jump[1]
        and outer_jump[2] == "-5"
    )


def toggle(instruction) -> list:
    if len(instruction) == 2:
        return ["dec" if instruction[0] == "inc" else "inc", instruction[1]]
    return ["cpy" if instruction[0] == "jnz" else "jnz", instruction[1], instruction[2]]


def run(a) -> int:
    program = [line.split(" ") for line in file_content.splitlines()]  # tgl changes it
    registers = {"a": a, "b": 0, "c": 0, "d": 0}
    i = 0
    while i < len(program):
        if is_multiply_loop(program, i):
            target, inner, outer = program[i + 1][1], program[i][2], program[i + 4][1]
            registers[target] += value(registers, program[i][1]) * registers[outer]
            registers[inner] = 0
            registers[outer] = 0
            i += 6
            continue

        if is_add_loop(program, i):
            target, counter = program[i][1], program[i + 1][1]
            registers[target] += registers[counter]
            registers[counter] = 0
            i += 3
            continue

        instruction = program[i]
        if instruction[0] == "cpy":
            if instruction[2] in registers:  # a toggled instruction can be invalid
                registers[instruction[2]] = value(registers, instruction[1])
        elif instruction[0] == "inc":
            registers[instruction[1]] += 1
        elif instruction[0] == "dec":
            registers[instruction[1]] -= 1
        elif instruction[0] == "jnz":
            if value(registers, instruction[1]) != 0:
                i += value(registers, instruction[2])
                continue
        elif instruction[0] == "tgl":
            target = i + value(registers, instruction[1])
            if 0 <= target < len(program):
                program[target] = toggle(program[target])
        i += 1
    return registers["a"]


part_1_res = run(7)
part_2_res = run(12)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
