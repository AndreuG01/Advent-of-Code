import sys

file_content = open(sys.argv[1]).read().splitlines()


def matches(string: str, other: str) -> int:
    return len([char for char in other if char in string])


part_1_res = 0
part_2_res = 0

for line in file_content:
    input_part, output_part = line.split(" | ")
    signals = input_part.split(" ")
    output = output_part.split(" ")

    part_1_res += len([digit for digit in output if len(digit) in [2, 3, 4, 7]])

    numbers = {}
    five_length_list = []
    six_length_list = []
    for signal in signals:
        if len(signal) == 2: numbers[1] = signal
        elif len(signal) == 4: numbers[4] = signal
        elif len(signal) == 3: numbers[7] = signal
        elif len(signal) == 7: numbers[8] = signal
        elif len(signal) == 5: five_length_list.append(signal)
        else: six_length_list.append(signal)

    # Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
    numbers[3] = [signal for signal in five_length_list if matches(signal, numbers[1]) == 2][0]
    five_length_list.remove(numbers[3])

    # Given a 4 and 2, 5, the 5 has 3 of its segments
    numbers[5] = [signal for signal in five_length_list if matches(signal, numbers[4]) == 3][0]
    five_length_list.remove(numbers[5])

    # The remaining number is the 2
    numbers[2] = five_length_list[0]

    # Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
    numbers[6] = [signal for signal in six_length_list if matches(signal, numbers[7]) != 3][0]
    six_length_list.remove(numbers[6])

    # Given a 4 and 0, 9, the 9 has its 4 segments
    numbers[9] = [signal for signal in six_length_list if matches(signal, numbers[4]) == 4][0]
    six_length_list.remove(numbers[9])

    # The remaining number is the 0
    numbers[0] = six_length_list[0]

    sorted_numbers = {"".join(sorted(signal)): number for number, signal in numbers.items()}
    part_2_res += int("".join([str(sorted_numbers["".join(sorted(digit))]) for digit in output]))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
