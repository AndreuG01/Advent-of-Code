import sys

file_content = open(sys.argv[1]).read().splitlines()

numbers = sorted([int(number) for number in file_content[0].split(",")])

# If we sort the numbers, the position closer to all the others is the middle one
mid_position = numbers[len(numbers) // 2]
part_1_res = sum([abs(number - mid_position) for number in numbers])


def summatory(number: int) -> int:
    return number * (number + 1) // 2


part_2_res = min([sum([summatory(abs(i - number)) for number in numbers]) for i in range(len(numbers))])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
