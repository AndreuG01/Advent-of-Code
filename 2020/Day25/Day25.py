import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

MODULUS = 20201227

card_key, door_key = [int(line) for line in file_content.splitlines()]

# The card's loop size is how many times 7 has to be transformed to get its key
loop_size = 0
value = 1
while value != card_key:
    value = value * 7 % MODULUS
    loop_size += 1

part_1_res = pow(door_key, loop_size, MODULUS)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
