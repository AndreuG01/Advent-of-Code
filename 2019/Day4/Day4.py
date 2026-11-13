import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def group_sizes(password: str) -> list[int]:
    # The digits never decrease, so equal digits are always next to each other
    sizes = [1]
    for i in range(1, len(password)):
        if password[i] == password[i - 1]:
            sizes[-1] += 1
        else:
            sizes.append(1)
    return sizes


def never_decreases(password: str) -> bool:
    return all(password[i] >= password[i - 1] for i in range(1, len(password)))


low, high = [int(value) for value in file_content.split("-")]
for number in range(low, high + 1):
    password = str(number)
    if not never_decreases(password):
        continue
    sizes = group_sizes(password)
    if max(sizes) >= 2:
        part_1_res += 1
    if 2 in sizes:
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
