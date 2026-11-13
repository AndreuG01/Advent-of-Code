import sys
from itertools import accumulate

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

digits = [int(char) for char in file_content]


def phase(signal: list[int]) -> list[int]:
    # The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
    # With running sums, each block is a single subtraction
    sums = [0] + list(accumulate(signal))
    size = len(signal)
    result = []
    for i in range(size):
        block = i + 1
        total = 0
        start = i
        sign = 1
        while start < size:
            total += sign * (sums[min(start + block, size)] - sums[start])
            sign = -sign
            start += 2 * block
        result.append(abs(total) % 10)
    return result


signal = digits
for _ in range(100):
    signal = phase(signal)
part_1_res = "".join(str(digit) for digit in signal[:8])

# The message is in the second half of the signal. There the pattern is only
# zeros and then ones, so each digit is the sum of itself and all the next ones
offset = int(file_content[:7])
total_size = len(digits) * 10000
if total_size // 2 <= offset < total_size:
    tail = [digits[i % len(digits)] for i in range(total_size - 1, offset - 1, -1)]
    for _ in range(100):
        tail = [value % 10 for value in accumulate(tail)]
    part_2_res = "".join(str(digit) for digit in tail[:-9:-1])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
