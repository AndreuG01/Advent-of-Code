import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

num_elves = int(file_content)


def steal_from_next() -> int:
    elves = deque(range(1, num_elves + 1))
    while len(elves) > 1:
        elves.rotate(-1)  # the current elf goes to the back
        elves.popleft()  # and the next one leaves
    return elves[0]


def steal_from_across() -> int:
    # Two halves: the current elf is the front of left, the one across is the
    # front of right. Removing from a deque's middle would be far too slow
    left = deque(range(1, num_elves // 2 + 1))
    right = deque(range(num_elves // 2 + 1, num_elves + 1))
    while left:
        right.popleft()
        right.append(left.popleft())
        # The current elf moved to the other side: balance the halves again
        if len(right) - len(left) > 1:
            left.append(right.popleft())
    return right[0]


part_1_res = steal_from_next()
part_2_res = steal_from_across()


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
