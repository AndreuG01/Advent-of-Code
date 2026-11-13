import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

pipes = {}
for line in file_content.splitlines():
    # e.g. "2 <-> 0, 3, 4"
    program, others = line.split(" <-> ")
    pipes[int(program)] = [int(other) for other in others.split(", ")]


def find_group(start: int) -> set:
    group = {start}
    pending = [start]
    while pending:
        for other in pipes[pending.pop()]:
            if other not in group:
                group.add(other)
                pending.append(other)
    return group


part_1_res = len(find_group(0))

pending_programs = set(pipes)
while pending_programs:
    pending_programs -= find_group(min(pending_programs))
    part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
