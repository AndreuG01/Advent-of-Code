import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

num_recipes = int(file_content)
target = [int(digit) for digit in file_content]

scores = [3, 7]
elf_1 = 0
elf_2 = 1
matched = 0  # scores checked so far against the target

while not part_2_res or len(scores) < num_recipes + 10:
    total = scores[elf_1] + scores[elf_2]
    if total >= 10:
        scores.append(total // 10)
    scores.append(total % 10)
    elf_1 = (elf_1 + 1 + scores[elf_1]) % len(scores)
    elf_2 = (elf_2 + 1 + scores[elf_2]) % len(scores)

    # A round can add two scores, so look at every new position
    while not part_2_res and matched + len(target) <= len(scores):
        if scores[matched:matched + len(target)] == target:
            part_2_res = matched
        matched += 1

part_1_res = "".join(str(score) for score in scores[num_recipes:num_recipes + 10])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
