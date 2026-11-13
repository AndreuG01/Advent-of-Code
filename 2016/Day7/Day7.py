import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def has_abba(string) -> bool:
    for i in range(len(string) - 3):
        a, b, c, d = string[i : i + 4]
        if a == d and b == c and a != b:
            return True
    return False


def supports_tls(supernets, hypernets) -> bool:
    return any(has_abba(part) for part in supernets) and not any(has_abba(part) for part in hypernets)


def supports_ssl(supernets, hypernets) -> bool:
    for part in supernets:
        for i in range(len(part) - 2):
            a, b, c = part[i : i + 3]
            if a == c and a != b and any(f"{b}{a}{b}" in hypernet for hypernet in hypernets):
                return True
    return False


for line in file_content.splitlines():
    # Splitting on the brackets leaves the hypernet sequences at the odd positions
    parts = re.split(r"\[|\]", line)
    supernets, hypernets = parts[0::2], parts[1::2]
    part_1_res += supports_tls(supernets, hypernets)
    part_2_res += supports_ssl(supernets, hypernets)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
