import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

workflows_text, parts_text = file_content.split("\n\n")

# workflows[name] = list of rules. A rule is (category, operator, value, target),
# and the last rule of each workflow has no condition: (None, None, None, target)
workflows = {}
for line in workflows_text.splitlines():
    name, rules_text = line[:-1].split("{")
    rules = []
    for rule in rules_text.split(","):
        if ":" in rule:
            condition, target = rule.split(":")
            rules.append((condition[0], condition[1], int(condition[2:]), target))
        else:
            rules.append((None, None, None, rule))
    workflows[name] = rules


def is_accepted(part):
    name = "in"
    while name not in ["A", "R"]:
        for category, operator, value, target in workflows[name]:
            if (category is None
                    or (operator == "<" and part[category] < value)
                    or (operator == ">" and part[category] > value)):
                name = target
                break
    return name == "A"


def count_accepted(name, ranges):
    # ranges[category] = [lowest, highest] of the parts still in this branch
    if name == "R":
        return 0
    if name == "A":
        res = 1
        for low, high in ranges.values():
            res *= high - low + 1
        return res

    res = 0
    for category, operator, value, target in workflows[name]:
        if category is None:
            res += count_accepted(target, ranges)
            break

        low, high = ranges[category]
        if operator == "<":
            matching, rest = [low, min(high, value - 1)], [max(low, value), high]
        else:
            matching, rest = [max(low, value + 1), high], [low, min(high, value)]

        if matching[0] <= matching[1]:
            res += count_accepted(target, {**ranges, category: matching})
        if rest[0] > rest[1]:
            break
        ranges = {**ranges, category: rest}
    return res


for line in parts_text.splitlines():
    part = {}
    for rating in line[1:-1].split(","):
        category, value = rating.split("=")
        part[category] = int(value)

    if is_accepted(part):
        part_1_res += sum(part.values())

part_2_res = count_accepted("in", {category: [1, 4000] for category in "xmas"})


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
