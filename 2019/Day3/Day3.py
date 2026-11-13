import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

directions = {"R": (1, 0), "L": (-1, 0), "U": (0, 1), "D": (0, -1)}


def wire_points(path: str) -> dict:
    # points[(x, y)] = the steps needed to reach that point for the first time
    points = {}
    x, y, steps = 0, 0, 0
    for move in path.split(","):
        dx, dy = directions[move[0]]
        for _ in range(int(move[1:])):
            x += dx
            y += dy
            steps += 1
            if (x, y) not in points:
                points[(x, y)] = steps
    return points


first_path, second_path = file_content.splitlines()
first = wire_points(first_path)
second = wire_points(second_path)
crossings = first.keys() & second.keys()

part_1_res = min(abs(x) + abs(y) for x, y in crossings)
part_2_res = min(first[point] + second[point] for point in crossings)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
