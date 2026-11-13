import sys
from collections import Counter

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def checksum(name) -> str:
    counts = Counter(name.replace("-", ""))
    # Most common letters first, ties in alphabetical order
    letters = sorted(counts, key=lambda letter: (-counts[letter], letter))
    return "".join(letters[:5])


def decrypt(name, sector) -> str:
    res = ""
    for char in name:
        if char == "-":
            res += " "
        else:
            res += chr((ord(char) - ord("a") + sector) % 26 + ord("a"))
    return res


for line in file_content.splitlines():
    # e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
    name, rest = line.rsplit("-", 1)
    sector, expected = rest.rstrip("]").split("[")
    sector = int(sector)

    if checksum(name) == expected:
        part_1_res += sector
        if "northpole" in decrypt(name, sector):
            part_2_res = sector


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
