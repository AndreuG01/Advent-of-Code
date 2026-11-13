import sys
from hashlib import md5

file_content = open(sys.argv[1]).read().strip()

part_1_res = ""
part_2_res = ""

door = md5(file_content.encode())
positions = [""] * 8  # the password of part 2 is filled in any order

index = 0
while "" in positions:
    digest = door.copy()
    digest.update(str(index).encode())
    digest = digest.hexdigest()
    index += 1

    if digest.startswith("00000"):
        if len(part_1_res) < 8:
            part_1_res += digest[5]
        position = int(digest[5], 16)
        if position < 8 and positions[position] == "":  # only the first one counts
            positions[position] = digest[6]

part_2_res = "".join(positions)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
