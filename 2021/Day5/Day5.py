import sys

file_content = open(sys.argv[1]).read().splitlines()


def count_overlaps(diagonals: bool) -> int:
    all_points_counter = {}
    for line in file_content:
        first, second = line.split(" -> ")
        x1, y1 = [int(num) for num in first.split(",")]
        x2, y2 = [int(num) for num in second.split(",")]

        if x1 != x2 and y1 != y2 and not diagonals: continue

        # Each step moves x and y by -1, 0 or 1
        step_x = (x2 > x1) - (x2 < x1)
        step_y = (y2 > y1) - (y2 < y1)
        for i in range(max(abs(x2 - x1), abs(y2 - y1)) + 1):
            point = (x1 + i * step_x, y1 + i * step_y)
            all_points_counter[point] = all_points_counter.get(point, 0) + 1

    return len([count for count in all_points_counter.values() if count > 1])


part_1_res = count_overlaps(False)
part_2_res = count_overlaps(True)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
