import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# parents[x] = the object that x orbits
parents = {}
for line in file_content.splitlines():
    center, satellite = line.split(")")
    parents[satellite] = center


def path_to_com(name: str) -> list[str]:
    path = []
    while name in parents:
        name = parents[name]
        path.append(name)
    return path


part_1_res = sum(len(path_to_com(name)) for name in parents)

# The transfers go up to the first common object and back down
if "YOU" in parents and "SAN" in parents:
    you = path_to_com("YOU")
    santa = path_to_com("SAN")
    common = set(you) & set(santa)
    part_2_res = len(set(you) - common) + len(set(santa) - common)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
