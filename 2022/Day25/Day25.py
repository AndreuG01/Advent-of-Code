import sys

file_content = open(sys.argv[1]).read().splitlines()


def snafu_to_decimal(snafu: str) -> int:
    number = 0
    for char in snafu:
        digit = {"=": -2, "-": -1}.get(char) if char in "=-" else int(char)
        number = number * 5 + digit
    return number


def decimal_to_snafu(number: int) -> str:
    snafu = ""
    while number > 0:
        # The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
        digit = (number + 2) % 5 - 2
        snafu = "=-012"[digit + 2] + snafu
        number = (number + 2) // 5
    return snafu


part_1_res = decimal_to_snafu(sum([snafu_to_decimal(line) for line in file_content]))
part_2_res = 0  # Day 25 has no puzzle for part 2


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
