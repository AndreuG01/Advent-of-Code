import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def seat_id(boarding_pass: str) -> int:
    # Each letter halves the range, so the pass is just a binary number
    # and row * 8 + column is that same number
    res = 0
    for char in boarding_pass:
        res = res * 2 + (1 if char in "BR" else 0)
    return res


seats = {seat_id(line) for line in file_content.splitlines()}

part_1_res = max(seats)

for seat in range(min(seats), max(seats)):
    if seat not in seats and seat - 1 in seats and seat + 1 in seats:
        part_2_res = seat


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
