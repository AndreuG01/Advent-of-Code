import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

foods = []
for line in file_content.splitlines():
    # e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
    ingredients, allergens = line.rstrip(")").split(" (contains ")
    foods.append((ingredients.split(" "), allergens.split(", ")))

# An allergen can only be in the ingredients that all its foods share
candidates = {}
for ingredients, allergens in foods:
    for allergen in allergens:
        if allergen in candidates:
            candidates[allergen] &= set(ingredients)
        else:
            candidates[allergen] = set(ingredients)

dangerous = set.union(*candidates.values())
for ingredients, _ in foods:
    part_1_res += sum(ingredient not in dangerous for ingredient in ingredients)

# Part 2: an allergen with only one ingredient left takes it from the others
found = {}
while len(found) < len(candidates):
    for allergen, options in candidates.items():
        if len(options) == 1:
            ingredient = options.pop()
            found[allergen] = ingredient
            for other in candidates.values():
                other.discard(ingredient)

part_2_res = ",".join(found[allergen] for allergen in sorted(found))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
