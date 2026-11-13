import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def fuel_for(mass: int) -> int:
    return mass // 3 - 2


def total_fuel(mass: int) -> int:
    # The fuel also has mass, so keep adding fuel until it needs none
    total = 0
    fuel = fuel_for(mass)
    while fuel > 0:
        total += fuel
        fuel = fuel_for(fuel)
    return total


for line in file_content.splitlines():
    part_1_res += fuel_for(int(line))
    part_2_res += total_fuel(int(line))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
