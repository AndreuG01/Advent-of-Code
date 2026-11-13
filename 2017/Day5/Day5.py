import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def count_steps(strange: bool) -> int:
    offsets = [int(line) for line in file_content.splitlines()]
    position = 0
    steps = 0
    while 0 <= position < len(offsets):
        jump = offsets[position]
        offsets[position] += -1 if strange and jump >= 3 else 1
        position += jump
        steps += 1
    return steps


part_1_res = count_steps(False)
part_2_res = count_steps(True)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
