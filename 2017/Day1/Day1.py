import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def captcha(digits: str, distance: int) -> int:
    total = 0
    for i in range(len(digits)):
        if digits[i] == digits[(i + distance) % len(digits)]:  # the list is circular
            total += int(digits[i])
    return total


part_1_res = captcha(file_content, 1)
part_2_res = captcha(file_content, len(file_content) // 2)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
