import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

num_rows = len(file_content)
num_cols = len(file_content[0])

# The (row, column) movements of each pipe
pipes = {
    "|": [(-1, 0), (1, 0)],
    "-": [(0, -1), (0, 1)],
    "L": [(-1, 0), (0, 1)],
    "J": [(-1, 0), (0, -1)],
    "7": [(1, 0), (0, -1)],
    "F": [(1, 0), (0, 1)],
}

for i, line in enumerate(file_content):
    if "S" in line:
        start = (i, line.index("S"))


def first_direction():
    # A neighbour is part of the loop if one of its ends points back to S
    for direction in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
        row, col = start[0] + direction[0], start[1] + direction[1]
        if 0 <= row < num_rows and 0 <= col < num_cols:
            ends = pipes.get(file_content[row][col], [])
            if (-direction[0], -direction[1]) in ends:
                return direction


# Walk the loop until we are back at S
loop = [start]
direction = first_direction()
pos = (start[0] + direction[0], start[1] + direction[1])
while pos != start:
    loop.append(pos)
    ends = pipes[file_content[pos[0]][pos[1]]]
    # Leave through the end we did not come from
    came_from = (-direction[0], -direction[1])
    direction = ends[1] if ends[0] == came_from else ends[0]
    pos = (pos[0] + direction[0], pos[1] + direction[1])

part_1_res = len(loop) // 2

# Shoelace formula for the area of the loop, and Pick's theorem to go from the
# area to the number of tiles inside it
area = 0
for i in range(len(loop)):
    row_1, col_1 = loop[i]
    row_2, col_2 = loop[(i + 1) % len(loop)]
    area += row_1 * col_2 - row_2 * col_1

part_2_res = abs(area) // 2 - len(loop) // 2 + 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
