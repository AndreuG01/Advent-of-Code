import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

REQUIRED = ["byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"]


def valid_year(value: str, low: int, high: int) -> bool:
    return len(value) == 4 and value.isdigit() and low <= int(value) <= high


def valid_height(value: str) -> bool:
    number, unit = value[:-2], value[-2:]
    if not number.isdigit():
        return False
    if unit == "cm":
        return 150 <= int(number) <= 193
    if unit == "in":
        return 59 <= int(number) <= 76
    return False


def valid_values(passport: dict) -> bool:
    hair = passport["hcl"]
    return (
        valid_year(passport["byr"], 1920, 2002)
        and valid_year(passport["iyr"], 2010, 2020)
        and valid_year(passport["eyr"], 2020, 2030)
        and valid_height(passport["hgt"])
        and len(hair) == 7 and hair[0] == "#" and all(c in "0123456789abcdef" for c in hair[1:])
        and passport["ecl"] in ["amb", "blu", "brn", "gry", "grn", "hzl", "oth"]
        and len(passport["pid"]) == 9 and passport["pid"].isdigit()
    )


for block in file_content.split("\n\n"):
    passport = dict(field.split(":") for field in block.split())
    if all(key in passport for key in REQUIRED):
        part_1_res += 1
        if valid_values(passport):
            part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
