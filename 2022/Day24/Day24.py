import sys

valley = open(sys.argv[1]).read().splitlines()
rows = len(valley)
columns = len(valley[0])


def is_free(row: int, column: int, time: int) -> bool:
    # The blizzards never change, so look back in the map instead of moving them
    if row < 0 or row >= rows or valley[row][column] == "#": return False
    if row == 0 or row == rows - 1: return True  # the blizzards never reach the entrance and the exit

    height = rows - 2
    width = columns - 2
    r = row - 1
    c = column - 1
    if valley[row][1 + (c - time) % width] == ">": return False
    if valley[row][1 + (c + time) % width] == "<": return False
    if valley[1 + (r - time) % height][column] == "v": return False
    if valley[1 + (r + time) % height][column] == "^": return False
    return True


def travel(start, goal, time: int) -> int:
    # Breadth first search, minute by minute. Returns the minute of arrival.
    positions = {start}
    while True:
        time += 1
        next_positions = set()
        for row, column in positions:
            for i, j in [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)]:
                if is_free(row + i, column + j, time):
                    next_positions.add((row + i, column + j))
        if goal in next_positions:
            return time
        positions = next_positions


start = (0, valley[0].index("."))
goal = (rows - 1, valley[rows - 1].index("."))

part_1_res = travel(start, goal, 0)
back = travel(goal, start, part_1_res)
part_2_res = travel(start, goal, back)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
