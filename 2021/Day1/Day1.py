import sys

file_content = open(sys.argv[1]).read().splitlines()

numbers = [int(line) for line in file_content]

part_1_res = 0
part_2_res = 0

for i in range(1, len(numbers)):
    if numbers[i] > numbers[i - 1]: part_1_res += 1

for i in range(3, len(numbers)):
    if sum(numbers[i - 2:i + 1]) > sum(numbers[i - 3:i]): part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
