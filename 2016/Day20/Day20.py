import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# The example uses a smaller range of addresses
max_ip = 9 if "example" in sys.argv[1] else 4294967295

ranges = sorted(tuple(int(number) for number in line.split("-")) for line in file_content.splitlines())

lowest = None
next_free = 0  # lowest address not blocked by the ranges seen so far
for start, end in ranges:
    if start > next_free:
        if lowest is None:
            lowest = next_free
        part_2_res += start - next_free
    next_free = max(next_free, end + 1)

part_2_res += max(0, max_ip + 1 - next_free)
part_1_res = next_free if lowest is None else lowest


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
