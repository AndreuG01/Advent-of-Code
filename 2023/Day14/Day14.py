import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0


def tilt_north(grid):
    num_rows = len(grid)
    num_cols = len(grid[0])
    for col in range(num_cols):
        free = 0  # First row a rock rolling north can reach
        for row in range(num_rows):
            if grid[row][col] == "#":
                free = row + 1
            elif grid[row][col] == "O":
                grid[row][col] = "."
                grid[free][col] = "O"
                free += 1


def rotate(grid):
    # Clockwise: after this, the old west side is the new north side
    return [list(row) for row in zip(*grid[::-1])]


def total_load(grid):
    res = 0
    for i, row in enumerate(grid):
        res += row.count("O") * (len(grid) - i)
    return res


def spin_cycle(grid):
    for _ in range(4):  # North, west, south and east
        tilt_north(grid)
        grid = rotate(grid)
    return grid


grid = [list(line) for line in file_content]
tilt_north(grid)
part_1_res = total_load(grid)

# The platform ends up repeating itself, so only the position in the loop matters
total_cycles = 1000000000
grid = [list(line) for line in file_content]
seen = {}
loads = []
cycle = 0
while True:
    key = "".join("".join(row) for row in grid)
    if key in seen:
        start = seen[key]
        loop_length = cycle - start
        part_2_res = loads[start + (total_cycles - start) % loop_length]
        break
    seen[key] = cycle
    loads.append(total_load(grid))
    grid = spin_cycle(grid)
    cycle += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
