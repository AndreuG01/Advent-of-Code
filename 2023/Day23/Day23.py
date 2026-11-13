import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

sys.setrecursionlimit(10000)

num_rows = len(file_content)
num_cols = len(file_content[0])

start = (0, file_content[0].index("."))
end = (num_rows - 1, file_content[-1].index("."))

slopes = {"^": (-1, 0), "v": (1, 0), "<": (0, -1), ">": (0, 1)}
all_directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]


def neighbours(pos, use_slopes):
    row, col = pos
    tile = file_content[row][col]
    directions = [slopes[tile]] if use_slopes and tile in slopes else all_directions
    res = []
    for row_dir, col_dir in directions:
        new_row, new_col = row + row_dir, col + col_dir
        if 0 <= new_row < num_rows and 0 <= new_col < num_cols and file_content[new_row][new_col] != "#":
            res.append((new_row, new_col))
    return res


def build_graph(use_slopes):
    # The map is made of long corridors: keep only the junctions and the length
    # of the corridors between them
    junctions = [start, end]
    for row in range(num_rows):
        for col in range(num_cols):
            if file_content[row][col] != "#" and len(neighbours((row, col), False)) > 2:
                junctions.append((row, col))

    graph = {junction: [] for junction in junctions}
    for junction in junctions:
        for first in neighbours(junction, use_slopes):
            previous, pos, length = junction, first, 1
            while pos not in graph:
                options = [option for option in neighbours(pos, use_slopes) if option != previous]
                if not options:
                    break  # A slope going against us
                previous, pos = pos, options[0]
                length += 1
            if pos in graph:
                graph[junction].append((pos, length))
    return graph


def longest_hike(graph):
    visited = set()

    def search(pos):
        if pos == end:
            return 0
        best = None
        visited.add(pos)
        for neighbour, length in graph[pos]:
            if neighbour not in visited:
                res = search(neighbour)
                if res is not None and (best is None or res + length > best):
                    best = res + length
        visited.remove(pos)
        return best

    return search(start)


part_1_res = longest_hike(build_graph(True))
part_2_res = longest_hike(build_graph(False))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
