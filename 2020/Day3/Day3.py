import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 1

grid = file_content.splitlines()


def count_trees(right: int, down: int) -> int:
    trees = 0
    col = 0
    for row in range(0, len(grid), down):
        if grid[row][col % len(grid[row])] == "#":  # the pattern repeats to the right
            trees += 1
        col += right
    return trees


part_1_res = count_trees(3, 1)

for right, down in [(1, 1), (3, 1), (5, 1), (7, 1), (1, 2)]:
    part_2_res *= count_trees(right, down)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
