import sys

file_content = open(sys.argv[1]).read().splitlines()

graph = {}
for line in file_content:
    first, second = line.split("-")
    graph.setdefault(first, []).append(second)
    graph.setdefault(second, []).append(first)


def count_paths(node: str, visited_small: set, can_repeat: bool) -> int:
    # Depth first search. visited_small has the small caves of the current path.
    if node == "end": return 1

    paths = 0
    for child in graph[node]:
        if child == "start": continue
        if child.isupper():
            paths += count_paths(child, visited_small, can_repeat)
        elif child not in visited_small:
            visited_small.add(child)
            paths += count_paths(child, visited_small, can_repeat)
            visited_small.remove(child)
        elif can_repeat:
            # Second visit to this small cave: it stays in visited_small and no more repeats are allowed
            paths += count_paths(child, visited_small, False)
    return paths


part_1_res = count_paths("start", set(), False)
part_2_res = count_paths("start", set(), True)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
