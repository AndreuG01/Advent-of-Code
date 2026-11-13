import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()

# The program only stops when a generated number equals register 0, so the
# program is this same loop written directly, reading its two constants from
# the input (the first line is the #ip one)
seed = int(lines[8].split(" ")[1])
multiplier = int(lines[12].split(" ")[2])


def next_value(value: int) -> int:
    bits = value | 65536
    value = seed
    while True:
        value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215
        if bits < 256:
            return value
        bits //= 256


# Part 1: the first number generated stops the program soonest.
# Part 2: the numbers end up repeating, so the last new one takes the longest
seen = set()
value = next_value(0)
part_1_res = value
while value not in seen:
    seen.add(value)
    part_2_res = value
    value = next_value(value)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
