import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

components = [tuple(int(port) for port in line.split("/")) for line in file_content.splitlines()]
used = [False] * len(components)


def build(port: int, length: int, strength: int) -> None:
    global part_1_res, longest, part_2_res
    part_1_res = max(part_1_res, strength)
    if (length, strength) > (longest, part_2_res):
        longest = length
        part_2_res = strength

    for i, (a, b) in enumerate(components):
        if used[i] or port not in (a, b):
            continue
        used[i] = True
        build(b if port == a else a, length + 1, strength + a + b)
        used[i] = False


longest = 0
build(0, 0, 0)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
