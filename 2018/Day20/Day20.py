import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

DIRECTIONS = {"N": (0, -1), "S": (0, 1), "E": (1, 0), "W": (-1, 0)}

# Walk the regex once. distances[room] = fewest doors from the start
distances = {(0, 0): 0}
positions = []  # where each open group started
x, y = 0, 0
for char in file_content[1:-1]:
    if char == "(":
        positions.append((x, y))
    elif char == ")":
        x, y = positions.pop()
    elif char == "|":
        x, y = positions[-1]
    else:
        dx, dy = DIRECTIONS[char]
        doors = distances[(x, y)] + 1
        x, y = x + dx, y + dy
        distances[(x, y)] = min(distances.get((x, y), doors), doors)

part_1_res = max(distances.values())
part_2_res = sum(1 for doors in distances.values() if doors >= 1000)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
