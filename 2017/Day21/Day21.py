import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def rotate(pattern: list) -> list:
    return ["".join(row) for row in zip(*pattern[::-1])]


def variants(pattern: list) -> list:
    found = []
    for _ in range(4):
        pattern = rotate(pattern)
        found.append(pattern)
        found.append(pattern[::-1])  # flipped
    return found


# Store every rotation and flip of each rule, so a lookup is enough
rules = {}
for line in file_content.splitlines():
    source, result = line.split(" => ")
    for variant in variants(source.split("/")):
        rules["/".join(variant)] = result.split("/")


def enhance(grid: list) -> list:
    block = 2 if len(grid) % 2 == 0 else 3
    new_grid = []
    for top in range(0, len(grid), block):
        new_rows = [""] * (block + 1)
        for left in range(0, len(grid), block):
            square = "/".join(row[left:left + block] for row in grid[top:top + block])
            for i, row in enumerate(rules[square]):
                new_rows[i] += row
        new_grid.extend(new_rows)
    return new_grid


def pixels_on(grid: list) -> int:
    return sum(row.count("#") for row in grid)


# The example only has rules for two enhancements
part_1_iterations = 2 if "example" in sys.argv[1] else 5
part_2_iterations = 2 if "example" in sys.argv[1] else 18

grid = [".#.", "..#", "###"]
for iteration in range(1, part_2_iterations + 1):
    grid = enhance(grid)
    if iteration == part_1_iterations:
        part_1_res = pixels_on(grid)
part_2_res = pixels_on(grid)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
