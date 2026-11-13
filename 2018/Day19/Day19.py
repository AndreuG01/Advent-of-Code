import sys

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

lines = file_content.splitlines()
ip_register = int(lines[0].split(" ")[1])
program = []
for line in lines[1:]:
    name, a, b, c = line.split(" ")
    program.append((name, int(a), int(b), int(c)))


def sum_of_divisors(number: int) -> int:
    return sum(i for i in range(1, number + 1) if number % i == 0)


def run(first_register: int) -> int:
    registers = [first_register, 0, 0, 0, 0, 0]
    ip = 0
    steps = 0
    while 0 <= ip < len(program):
        # The program jumps to the end to prepare a number, comes back to
        # instruction 1 and then adds up the divisors of that number with two
        # nested loops: far too slow to run, so do it directly
        if ip == 1 and steps > 1:
            return sum_of_divisors(max(registers))

        registers[ip_register] = ip
        name, a, b, c = program[ip]
        registers[c] = OPERATIONS[name](registers, a, b)
        ip = registers[ip_register] + 1
        steps += 1
    return registers[0]


part_1_res = run(0)
part_2_res = run(1)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
