import sys
import re
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# For each element, the floors of its generator and of its microchip
elements = {}
for floor, line in enumerate(file_content.splitlines()):
    for element in re.findall(r"(\w+) generator", line):
        elements.setdefault(element, [0, 0])[0] = floor
    for element in re.findall(r"(\w+)-compatible microchip", line):
        elements.setdefault(element, [0, 0])[1] = floor

num_floors = len(file_content.splitlines())


def is_safe(pairs) -> bool:
    generator_floors = {generator for generator, _ in pairs}
    # A chip away from its generator is fried if any other generator is there
    return all(generator == chip or chip not in generator_floors for generator, chip in pairs)


def next_states(elevator, pairs):
    # Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
    items = [(i, kind) for i, pair in enumerate(pairs) for kind in (0, 1) if pair[kind] == elevator]

    for new_floor in (elevator - 1, elevator + 1):
        if not 0 <= new_floor < num_floors:
            continue
        for a in range(len(items)):
            for b in range(a, len(items)):  # a == b carries a single item
                new_pairs = [list(pair) for pair in pairs]
                for i, kind in {items[a], items[b]}:
                    new_pairs[i][kind] = new_floor
                new_pairs = tuple(sorted(tuple(pair) for pair in new_pairs))
                if is_safe(new_pairs):
                    yield new_floor, new_pairs


def min_steps(pairs) -> int:
    # Elements are interchangeable, so the state only keeps the sorted pairs of
    # floors: this is what makes the search small enough
    start = (0, tuple(sorted(tuple(pair) for pair in pairs)))
    goal = (num_floors - 1, tuple([(num_floors - 1, num_floors - 1)] * len(pairs)))

    seen = {start}
    queue = deque([(start, 0)])
    while queue:
        state, steps = queue.popleft()
        if state == goal:
            return steps
        for new_state in next_states(*state):
            if new_state not in seen:
                seen.add(new_state)
                queue.append((new_state, steps + 1))
    return -1


pairs = list(elements.values())
part_1_res = min_steps(pairs)
# Part 2: two more elements, with generator and chip on the first floor
part_2_res = min_steps(pairs + [[0, 0], [0, 0]])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
