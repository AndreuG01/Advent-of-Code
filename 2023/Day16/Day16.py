import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

num_rows = len(file_content)
num_cols = len(file_content[0])


def next_directions(tile, direction):
    row_dir, col_dir = direction
    if tile == "/":
        return [(-col_dir, -row_dir)]
    if tile == "\\":
        return [(col_dir, row_dir)]
    if tile == "|" and col_dir != 0:
        return [(-1, 0), (1, 0)]
    if tile == "-" and row_dir != 0:
        return [(0, -1), (0, 1)]
    return [direction]


def energized(start_row, start_col, start_direction):
    seen = set()
    beams = [(start_row, start_col, start_direction)]
    while beams:
        beam = beams.pop()
        row, col, direction = beam
        if not (0 <= row < num_rows and 0 <= col < num_cols) or beam in seen:
            continue
        seen.add(beam)
        for new_direction in next_directions(file_content[row][col], direction):
            beams.append((row + new_direction[0], col + new_direction[1], new_direction))

    return len({(row, col) for row, col, _ in seen})


part_1_res = energized(0, 0, (0, 1))

# Part 2: the beam can enter from any edge tile, heading away from that edge
for row in range(num_rows):
    part_2_res = max(part_2_res, energized(row, 0, (0, 1)), energized(row, num_cols - 1, (0, -1)))
for col in range(num_cols):
    part_2_res = max(part_2_res, energized(0, col, (1, 0)), energized(num_rows - 1, col, (-1, 0)))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
