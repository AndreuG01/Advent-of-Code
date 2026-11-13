import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# North, east, south, west: turning right moves one place forward in this list
directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]

x, y, facing = 0, 0, 0
visited = {(0, 0)}
for instruction in file_content.split(", "):
    turn, blocks = instruction[0], int(instruction[1:])
    facing = (facing + (1 if turn == "R" else -1)) % 4
    dx, dy = directions[facing]
    # Walk block by block: part 2 also counts the corners we only pass through
    for _ in range(blocks):
        x += dx
        y += dy
        if (x, y) in visited and part_2_res == 0:
            part_2_res = abs(x) + abs(y)
        visited.add((x, y))

part_1_res = abs(x) + abs(y)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
