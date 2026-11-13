import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# reactions[chemical] = (quantity made, [(quantity needed, ingredient), ...])
reactions = {}
for line in file_content.splitlines():
    ingredients, result = line.split(" => ")
    quantity, chemical = result.split(" ")
    needed = []
    for ingredient in ingredients.split(", "):
        amount, name = ingredient.split(" ")
        needed.append((int(amount), name))
    reactions[chemical] = (int(quantity), needed)


def ore_for(fuel: int) -> int:
    ore = 0
    leftovers = defaultdict(int)
    pending = [(fuel, "FUEL")]
    while pending:
        amount, chemical = pending.pop()
        if chemical == "ORE":
            ore += amount
            continue
        used = min(amount, leftovers[chemical])
        leftovers[chemical] -= used
        amount -= used
        if amount == 0:
            continue
        quantity, needed = reactions[chemical]
        times = (amount + quantity - 1) // quantity
        leftovers[chemical] += times * quantity - amount
        for ingredient_amount, ingredient in needed:
            pending.append((ingredient_amount * times, ingredient))
    return ore


part_1_res = ore_for(1)

# The ore grows with the fuel, so binary search the most fuel we can pay for
available = 1000000000000
low = 1
high = available
while low < high:
    middle = (low + high + 1) // 2
    if ore_for(middle) <= available:
        low = middle
    else:
        high = middle - 1
part_2_res = low


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
