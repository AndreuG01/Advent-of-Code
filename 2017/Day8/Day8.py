import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

conditions = {
    ">": lambda a, b: a > b,
    "<": lambda a, b: a < b,
    ">=": lambda a, b: a >= b,
    "<=": lambda a, b: a <= b,
    "==": lambda a, b: a == b,
    "!=": lambda a, b: a != b,
}

registers = defaultdict(int)
for line in file_content.splitlines():
    # e.g. "c inc -20 if c == 10"
    register, action, amount, _, other, comparison, value = line.split()
    if conditions[comparison](registers[other], int(value)):
        registers[register] += int(amount) if action == "inc" else -int(amount)
        part_2_res = max(part_2_res, registers[register])

part_1_res = max(registers.values())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
