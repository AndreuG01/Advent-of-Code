import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

rules_block, messages_block = file_content.split("\n\n")
messages = messages_block.splitlines()

# rules[number] is a letter, or a list of options, each a list of rule numbers
rules = {}
for line in rules_block.splitlines():
    number, rule = line.split(": ")
    if rule.startswith('"'):
        rules[int(number)] = rule[1]
    else:
        rules[int(number)] = [[int(val) for val in option.split(" ")] for option in rule.split(" | ")]


def match(rule: int, message: str, pos: int) -> set:
    # Returns every position where the rule can end when it starts at pos
    if pos >= len(message):
        return set()
    if isinstance(rules[rule], str):
        return {pos + 1} if message[pos] == rules[rule] else set()

    ends = set()
    for option in rules[rule]:
        positions = {pos}
        for sub_rule in option:
            positions = {end for start in positions for end in match(sub_rule, message, start)}
        ends |= positions
    return ends


def count_valid() -> int:
    return sum(len(message) in match(0, message, 0) for message in messages)


part_1_res = count_valid()

# Part 2: the loops are fine, because every rule uses at least one letter
# before going back to itself, so the matching always ends
rules[8] = [[42], [42, 8]]
rules[11] = [[42, 31], [42, 11, 31]]
part_2_res = count_valid()


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
