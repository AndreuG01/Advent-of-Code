import sys
from collections import deque
from hashlib import md5

file_content = open(sys.argv[1]).read().strip()

part_1_res = ""
part_2_res = 0

moves = [("U", 0, -1), ("D", 0, 1), ("L", -1, 0), ("R", 1, 0)]

# Breadth first: the first path to arrive is the shortest one, and every path
# has to be followed to its end to find the longest
queue = deque([(0, 0, "")])
while queue:
    x, y, path = queue.popleft()
    if (x, y) == (3, 3):
        if part_1_res == "":
            part_1_res = path
        part_2_res = len(path)  # paths come out from shorter to longer
        continue  # the path ends as soon as it reaches the vault

    digest = md5(f"{file_content}{path}".encode()).hexdigest()
    for i, (name, dx, dy) in enumerate(moves):
        new_x, new_y = x + dx, y + dy
        if 0 <= new_x < 4 and 0 <= new_y < 4 and digest[i] in "bcdef":
            queue.append((new_x, new_y, path + name))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
