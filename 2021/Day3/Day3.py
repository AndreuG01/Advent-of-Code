import sys

file_content = open(sys.argv[1]).read().splitlines()


def count_zero_freq(numbers: list) -> list:
    return [sum([1 for number in numbers if number[i] == "0"]) for i in range(len(numbers[0]))]


def find_rating(numbers: list, most_common: bool) -> int:
    numbers = list(numbers)
    idx_to_compare = 0
    while len(numbers) != 1:
        # Every time that we remove elements, we have to recalculate the frequencies
        zeros_win = count_zero_freq(numbers)[idx_to_compare] > len(numbers) // 2
        keep = "0" if zeros_win == most_common else "1"
        numbers = [number for number in numbers if number[idx_to_compare] == keep]
        idx_to_compare += 1
    return int(numbers[0], 2)


gamma_rate = ""
epsilon_rate = ""
for zeros in count_zero_freq(file_content):
    if zeros > len(file_content) // 2:
        gamma_rate += "0"
        epsilon_rate += "1"
    else:
        gamma_rate += "1"
        epsilon_rate += "0"

part_1_res = int(gamma_rate, 2) * int(epsilon_rate, 2)
part_2_res = find_rating(file_content, True) * find_rating(file_content, False)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
