import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()
initial = lines[0].split(": ")[1]

# Only the rules that grow a plant matter
rules = set()
for line in lines[2:]:
    pattern, result = line.split(" => ")
    if result == "#":
        rules.add(pattern)


def next_generation(pots: set) -> set:
    new_pots = set()
    for pot in range(min(pots) - 2, max(pots) + 3):
        pattern = "".join("#" if pot + i in pots else "." for i in range(-2, 3))
        if pattern in rules:
            new_pots.add(pot)
    return new_pots


def shape(pots: set) -> tuple:
    # The plants without their position
    first = min(pots)
    return tuple(sorted(pot - first for pot in pots))


pots = {i for i, pot in enumerate(initial) if pot == "#"}
GENERATIONS = 50000000000

generation = 0
while True:
    new_pots = next_generation(pots)
    generation += 1

    if generation == 20:
        part_1_res = sum(new_pots)

    # Once the shape stops changing it only slides sideways every generation
    if generation > 20 and shape(new_pots) == shape(pots):
        shift = min(new_pots) - min(pots)
        part_2_res = sum(new_pots) + (GENERATIONS - generation) * shift * len(new_pots)
        break
    pots = new_pots


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
