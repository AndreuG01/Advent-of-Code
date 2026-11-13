import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

start_a, start_b = [int(line.split()[-1]) for line in file_content.splitlines()]

FACTOR_A = 16807
FACTOR_B = 48271
DIVISOR = 2147483647
LOW_BITS = 0xFFFF

a = start_a
b = start_b
for _ in range(40_000_000):
    a = a * FACTOR_A % DIVISOR
    b = b * FACTOR_B % DIVISOR
    if a & LOW_BITS == b & LOW_BITS:
        part_1_res += 1

# Part 2: each generator only hands over multiples of 4 and 8
a = start_a
b = start_b
for _ in range(5_000_000):
    a = a * FACTOR_A % DIVISOR
    while a % 4 != 0:
        a = a * FACTOR_A % DIVISOR
    b = b * FACTOR_B % DIVISOR
    while b % 8 != 0:
        b = b * FACTOR_B % DIVISOR
    if a & LOW_BITS == b & LOW_BITS:
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
