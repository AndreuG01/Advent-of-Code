import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

weights = {}
children = {}
for line in file_content.splitlines():
    # e.g. "fwft (72) -> ktlj, cntj, xhth"
    words = line.replace(",", "").split()
    name = words[0]
    weights[name] = int(words[1].strip("()"))
    children[name] = words[3:]

# The bottom program is the only one nobody holds
held = {child for above in children.values() for child in above}
part_1_res = next(name for name in weights if name not in held)


def tower_weight(name: str) -> int:
    return weights[name] + sum(tower_weight(child) for child in children[name])


def fixed_weight(name: str, target: int) -> int:
    towers = [tower_weight(child) for child in children[name]]
    # The odd tower out is the only one with a weight nobody else has
    for child, tower in zip(children[name], towers):
        if towers.count(tower) == 1 and len(towers) > 2:
            others = next(other for other in towers if other != tower)
            return fixed_weight(child, others)
    # The disc above is balanced, so this program is the wrong one
    return weights[name] + target - tower_weight(name)


part_2_res = fixed_weight(part_1_res, tower_weight(part_1_res))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
