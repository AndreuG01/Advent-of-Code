import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

depth = 0
in_garbage = False
i = 0
while i < len(file_content):
    char = file_content[i]
    if in_garbage:
        if char == "!":
            i += 1  # skip the canceled character
        elif char == ">":
            in_garbage = False
        else:
            part_2_res += 1
    elif char == "<":
        in_garbage = True
    elif char == "{":
        depth += 1
        part_1_res += depth
    elif char == "}":
        depth -= 1
    i += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
