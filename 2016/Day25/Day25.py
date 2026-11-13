import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = "Merry Christmas!"

program = [line.split(" ") for line in file_content.splitlines()]


def value(registers, operand) -> int:
    return registers[operand] if operand in registers else int(operand)


def is_add_loop(i) -> bool:
    # "inc x, dec y, jnz y -2" adds y to x one by one
    if i + 2 >= len(program):
        return False
    first, second, third = program[i], program[i + 1], program[i + 2]
    return first[0] == "inc" and second[0] == "dec" and third[0] == "jnz" and third[1] == second[1] and third[2] == "-2"


def is_clock(a) -> bool:
    registers = {"a": a, "b": 0, "c": 0, "d": 0}
    expected = 0
    seen = set()  # program states right after each output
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
        elif instruction[0] == "jnz":
            if value(registers, instruction[1]) != 0:
                i += value(registers, instruction[2])
                continue
        elif instruction[0] == "out":
            if value(registers, instruction[1]) != expected:
                return False
            expected = 1 - expected
            # Back in a state already seen: the signal repeats forever
            state = (i, expected, *registers.values())
            if state in seen:
                return True
            seen.add(state)
        i += 1
    return False


a = 1
while not is_clock(a):
    a += 1
part_1_res = a


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
