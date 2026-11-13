import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# rules[colour] = list of (amount, inner colour)
rules = {}
for line in file_content.splitlines():
    # e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
    outer, inner = line.rstrip(".").split(" bags contain ")
    rules[outer] = []
    if inner != "no other bags":
        for bag in inner.split(", "):
            words = bag.split(" ")
            rules[outer].append((int(words[0]), f"{words[1]} {words[2]}"))


def contains_gold(colour: str, memo: dict) -> bool:
    if colour not in memo:
        memo[colour] = any(inner == "shiny gold" or contains_gold(inner, memo) for _, inner in rules[colour])
    return memo[colour]


memo = {}
part_1_res = sum(contains_gold(colour, memo) for colour in rules)


def bags_inside(colour: str) -> int:
    return sum(amount * (1 + bags_inside(inner)) for amount, inner in rules[colour])


part_2_res = bags_inside("shiny gold")


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
