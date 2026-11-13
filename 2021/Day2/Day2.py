import sys

file_content = open(sys.argv[1]).read().splitlines()

horizontal_count = 0
vertical_count = 0

horizontal_count_2 = 0
vertical_count_2 = 0
aim = 0

for line in file_content:
    direction, number = line.split(" ")
    number = int(number)
    if direction == "forward":
        horizontal_count += number
        horizontal_count_2 += number
        vertical_count_2 += number * aim
    elif direction == "down":
        vertical_count += number
        aim += number
    elif direction == "up":
        vertical_count -= number
        aim -= number

part_1_res = horizontal_count * vertical_count
part_2_res = horizontal_count_2 * vertical_count_2


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
