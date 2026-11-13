import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

num_rows = len(file_content)
num_cols = len(file_content[0])

for i, line in enumerate(file_content):
    if "S" in line:
        start = (i, line.index("S"))

# The example asks for 6 steps instead of 64
steps = 6 if "example" in sys.argv[1] else 64

reachable = {start}
for _ in range(steps):
    new_reachable = set()
    for row, col in reachable:
        for new_row, new_col in [(row - 1, col), (row + 1, col), (row, col - 1), (row, col + 1)]:
            if 0 <= new_row < num_rows and 0 <= new_col < num_cols and file_content[new_row][new_col] != "#":
                new_reachable.add((new_row, new_col))
    reachable = new_reachable

part_1_res = len(reachable)


def infinite_counts(target):
    # The map repeats forever, and the frontier grows in a regular way: the plots
    # reachable every two map widths follow a quadratic. Walks until the second
    # differences settle, then extends the sequence up to the target
    period = 2 * num_rows
    remainder = target % period

    visited = {start}
    frontier = [start]
    reached = [1, 0]  # Plots first reached at an even and at an odd number of steps
    values = []
    step = 0
    while True:
        if step % period == remainder:
            values.append(reached[step % 2])
            if step == target:
                return values[-1]
            if len(values) >= 5:
                first_diffs = [values[i + 1] - values[i] for i in range(len(values) - 1)]
                second_diffs = [first_diffs[i + 1] - first_diffs[i] for i in range(len(first_diffs) - 1)]
                if second_diffs[-1] == second_diffs[-2] == second_diffs[-3]:
                    remaining = (target - step) // period
                    first_diff = first_diffs[-1]
                    second_diff = second_diffs[-1]
                    return (values[-1] + remaining * first_diff
                            + second_diff * remaining * (remaining + 1) // 2)

        step += 1
        new_frontier = []
        for row, col in frontier:
            for new_pos in [(row - 1, col), (row + 1, col), (row, col - 1), (row, col + 1)]:
                if new_pos not in visited and file_content[new_pos[0] % num_rows][new_pos[1] % num_cols] != "#":
                    visited.add(new_pos)
                    new_frontier.append(new_pos)
        reached[step % 2] += len(new_frontier)
        frontier = new_frontier


# The example gives the result for 5000 steps
part_2_res = infinite_counts(5000 if "example" in sys.argv[1] else 26501365)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
