import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = [line.split() for line in file_content.splitlines()]


def value_of(registers: dict, operand: str) -> int:
    return registers[operand] if operand.isalpha() else int(operand)


def run(a: int, stop: int) -> tuple:
    registers = defaultdict(int)
    registers["a"] = a
    position = 0
    mul_count = 0
    while 0 <= position < len(program) and position != stop:
        name, x, y = program[position]
        y = value_of(registers, y)
        if name == "set":
            registers[x] = y
        elif name == "sub":
            registers[x] -= y
        elif name == "mul":
            registers[x] *= y
            mul_count += 1
        elif name == "jnz":
            if value_of(registers, x) != 0:
                position += y
                continue
        position += 1
    return registers, mul_count


def is_prime(number: int) -> bool:
    divisor = 2
    while divisor * divisor <= number:
        if number % divisor == 0:
            return False
        divisor += 1
    return True


part_1_res = run(0, -1)[1]

# Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
# that set f to 0 when b is not prime, then add 1 to h and move b forward until it
# reaches c. So h ends as the count of non primes from b to c, in jumps of the
# value in the instruction before the last ("sub b -17").
registers, _ = run(1, 8)
jump = -int(program[-2][2])
for number in range(registers["b"], registers["c"] + 1, jump):
    if not is_prime(number):
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
