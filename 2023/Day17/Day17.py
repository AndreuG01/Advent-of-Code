import sys
from heapq import heappush, heappop

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

grid = [[int(char) for char in line] for line in file_content]
num_rows = len(grid)
num_cols = len(grid[0])


def least_heat_loss(min_straight, max_straight):
    # Dijkstra. After each move the crucible must turn, so the state only needs
    # the position and whether the last move was horizontal or vertical
    queue = [(0, 0, 0, 0), (0, 0, 0, 1)]
    best = {}
    while queue:
        heat, row, col, vertical = heappop(queue)
        if row == num_rows - 1 and col == num_cols - 1:
            return heat
        if best.get((row, col, vertical), heat + 1) <= heat:
            continue
        best[(row, col, vertical)] = heat

        # Turn and go straight for every allowed distance, on both sides
        for sign in [-1, 1]:
            new_heat = heat
            for steps in range(1, max_straight + 1):
                new_row = row + (0 if vertical else sign * steps)
                new_col = col + (sign * steps if vertical else 0)
                if not (0 <= new_row < num_rows and 0 <= new_col < num_cols):
                    break
                new_heat += grid[new_row][new_col]
                if steps >= min_straight:
                    heappush(queue, (new_heat, new_row, new_col, 1 - vertical))


part_1_res = least_heat_loss(1, 3)
part_2_res = least_heat_loss(4, 10)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
