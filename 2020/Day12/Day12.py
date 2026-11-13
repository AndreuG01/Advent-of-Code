import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

MOVES = {"N": (0, 1), "S": (0, -1), "E": (1, 0), "W": (-1, 0)}

instructions = [(line[0], int(line[1:])) for line in file_content.splitlines()]


def turn_right(x: int, y: int, degrees: int) -> tuple[int, int]:
    for _ in range(degrees // 90):
        x, y = y, -x
    return x, y


# Part 1: (d_x, d_y) is the direction the ship is facing
x, y = 0, 0
d_x, d_y = 1, 0
for action, value in instructions:
    if action in MOVES:
        x += MOVES[action][0] * value
        y += MOVES[action][1] * value
    elif action == "F":
        x += d_x * value
        y += d_y * value
    else:
        d_x, d_y = turn_right(d_x, d_y, value if action == "R" else 360 - value)
part_1_res = abs(x) + abs(y)

# Part 2: the same, but N, S, E and W move the waypoint (w_x, w_y)
x, y = 0, 0
w_x, w_y = 10, 1
for action, value in instructions:
    if action in MOVES:
        w_x += MOVES[action][0] * value
        w_y += MOVES[action][1] * value
    elif action == "F":
        x += w_x * value
        y += w_y * value
    else:
        w_x, w_y = turn_right(w_x, w_y, value if action == "R" else 360 - value)
part_2_res = abs(x) + abs(y)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
