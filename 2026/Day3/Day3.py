import sys
from itertools import combinations

file_content = open(sys.argv[1]).read().splitlines()

part_1_res = 0
part_2_res = 0

for curr_pos, line in enumerate(file_content):
    idxs = [i for i in range(len(line)) if line[i] == "#"]
    tuples = list(combinations(idxs, 2))
    # print(f"line {curr_pos}, {idxs}")
    for start, end in tuples:
        # start, end = idxs[i], idxs[i+1]
        # print(f"\t{start}, {end}")
        # print(f"\t{curr_pos + end - start}, skip: {not (curr_pos + end - start <= len(file_content) - 1)}")
        if curr_pos + end - start <= len(file_content) - 1:
            target_line = file_content[curr_pos + end - start]
        else: continue
            
        if target_line[start] == "#" and target_line[end] == "#":
            part_1_res += 1


# Part 2: squares can be tilted too. Two corners (r1, c1) and (r2, c2) give a side;
# turning that side 90 degrees, to either side, gives the other two corners.
positions = {(row, col) for row, line in enumerate(file_content) for col in range(len(line)) if line[col] == "#"}
for (r1, c1), (r2, c2) in combinations(positions, 2):
    dr, dc = r2 - r1, c2 - c1
    for side in (1, -1):
        if (r1 - side * dc, c1 + side * dr) in positions and (r2 - side * dc, c2 + side * dr) in positions:
            part_2_res += 1
part_2_res //= 4  # every square was found once from each of its 4 sides


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
