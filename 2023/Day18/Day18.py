import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

directions = {"R": (0, 1), "D": (1, 0), "L": (0, -1), "U": (-1, 0)}


def lagoon_size(plan):
    # Shoelace formula for the area inside the path, and Pick's theorem to add
    # the outer half of the trench
    row, col = 0, 0
    area = 0
    perimeter = 0
    for direction, meters in plan:
        new_row = row + directions[direction][0] * meters
        new_col = col + directions[direction][1] * meters
        area += row * new_col - new_row * col
        perimeter += meters
        row, col = new_row, new_col
    return abs(area) // 2 + perimeter // 2 + 1


plan = []
hex_plan = []
for line in file_content:
    direction, meters, color = line.split(" ")
    plan.append((direction, int(meters)))
    # Part 2: (#70c710) means 0x70c71 meters in direction 0
    hex_plan.append(("RDLU"[int(color[7])], int(color[2:7], 16)))

part_1_res = lagoon_size(plan)
part_2_res = lagoon_size(hex_plan)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
