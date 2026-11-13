import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()
start = (len(lines) // 2, len(lines[0]) // 2)

infected = set()
for row, line in enumerate(lines):
    for col, node in enumerate(line):
        if node == "#":
            infected.add((row, col))
first_infected = set(infected)

row, col = start
d_row, d_col = -1, 0
for _ in range(10_000):
    if (row, col) in infected:
        d_row, d_col = d_col, -d_row  # right
        infected.remove((row, col))
    else:
        d_row, d_col = -d_col, d_row  # left
        infected.add((row, col))
        part_1_res += 1
    row += d_row
    col += d_col

# Part 2: nodes go clean -> weakened -> infected -> flagged -> clean
CLEAN, WEAKENED, INFECTED, FLAGGED = 0, 1, 2, 3
nodes = {node: INFECTED for node in first_infected}
row, col = start
d_row, d_col = -1, 0
for _ in range(10_000_000):
    state = nodes.get((row, col), CLEAN)
    if state == CLEAN:
        d_row, d_col = -d_col, d_row  # left
    elif state == INFECTED:
        d_row, d_col = d_col, -d_row  # right
    elif state == FLAGGED:
        d_row, d_col = -d_row, -d_col  # back
    else:
        part_2_res += 1  # a weakened node becomes infected
    nodes[(row, col)] = (state + 1) % 4
    row += d_row
    col += d_col


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
