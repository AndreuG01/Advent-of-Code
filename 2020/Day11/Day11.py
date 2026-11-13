import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

grid = [list(line) for line in file_content.splitlines()]
rows, cols = len(grid), len(grid[0])
DIRECTIONS = [(-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1)]


def adjacent_seats(row: int, col: int) -> list:
    res = []
    for d_row, d_col in DIRECTIONS:
        r, c = row + d_row, col + d_col
        if 0 <= r < rows and 0 <= c < cols and grid[r][c] != ".":
            res.append((r, c))
    return res


def visible_seats(row: int, col: int) -> list:
    res = []
    for d_row, d_col in DIRECTIONS:
        r, c = row + d_row, col + d_col
        while 0 <= r < rows and 0 <= c < cols:
            if grid[r][c] != ".":
                res.append((r, c))
                break
            r += d_row
            c += d_col
    return res


def simulate(neighbours_of, tolerance: int) -> int:
    # The neighbours of a seat never change, so they are found only once
    neighbours = {}
    for row in range(rows):
        for col in range(cols):
            if grid[row][col] != ".":
                neighbours[(row, col)] = neighbours_of(row, col)

    occupied = set()
    while True:
        new_occupied = set()
        for seat, seats in neighbours.items():
            count = sum(other in occupied for other in seats)
            if (seat not in occupied and count == 0) or (seat in occupied and count < tolerance):
                new_occupied.add(seat)
        if new_occupied == occupied:
            return len(occupied)
        occupied = new_occupied


part_1_res = simulate(adjacent_seats, 4)
part_2_res = simulate(visible_seats, 5)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
