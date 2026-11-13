import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

# Not using a stack since the input comes in reverse order: position 0 is the top
stacks_part1 = [[] for _ in range(10)]
stacks_part2 = [[] for _ in range(10)]
fill_done = False

for line in file_content:
    match = re.fullmatch(r"move ([0-9]+) from ([0-9]+) to ([0-9]+)", line)
    if match:
        how, origin, to = [int(num) for num in match.groups()]
        origin -= 1
        to -= 1
        for _ in range(how):
            stacks_part1[to].insert(0, stacks_part1[origin].pop(0))
        stacks_part2[to] = stacks_part2[origin][:how] + stacks_part2[to]
        stacks_part2[origin] = stacks_part2[origin][how:]
    else:
        for idx, char in enumerate(line, start=1):
            if char == "1": fill_done = True
            if not fill_done and char not in " []":
                stacks_part1[idx // 4].append(char)
                stacks_part2[idx // 4].append(char)

part_1_res = "".join([stack[0] for stack in stacks_part1 if stack])
part_2_res = "".join([stack[0] for stack in stacks_part2 if stack])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
