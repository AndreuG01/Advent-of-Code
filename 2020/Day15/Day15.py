import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

numbers = [int(val) for val in file_content.split(",")]


def number_spoken(turns: int) -> int:
    # last_turn[n] = the last turn n was spoken, without the most recent number.
    # A number can't be higher than the turns, so a list is faster than a dict
    last_turn = [0] * max(turns, max(numbers) + 1)
    for i, val in enumerate(numbers[:-1]):
        last_turn[val] = i + 1
    last = numbers[-1]
    for turn in range(len(numbers), turns):
        spoken = turn - last_turn[last] if last_turn[last] else 0
        last_turn[last] = turn
        last = spoken
    return last


part_1_res = number_spoken(2020)
part_2_res = number_spoken(30000000)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
