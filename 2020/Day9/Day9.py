import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

numbers = [int(line) for line in file_content.splitlines()]
preamble = 5 if len(numbers) < 100 else 25  # the example uses a shorter preamble


def is_sum_of_two(target: int, previous) -> bool:
    seen = set(previous)
    return any(target - val in seen and target - val != val for val in previous)


for i in range(preamble, len(numbers)):
    if not is_sum_of_two(numbers[i], numbers[i - preamble:i]):
        part_1_res = numbers[i]
        break

# Part 2: all numbers are positive, so a window that grows on the right
# when the sum is short and shrinks on the left when it is too big finds the range
start = 0
total = 0
for end in range(len(numbers)):
    total += numbers[end]
    while total > part_1_res:
        total -= numbers[start]
        start += 1
    if total == part_1_res and end > start:
        window = numbers[start:end + 1]
        part_2_res = min(window) + max(window)
        break


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
