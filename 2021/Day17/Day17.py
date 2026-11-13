import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

# "target area: x=20..30, y=-10..-5"
target = [int(num) for num in re.findall(r"-?\d+", file_content[0])]


def launch(velocity_x: int, velocity_y: int) -> int:
    # Returns the highest y reached, or -1 if the probe never stops inside the target
    x = 0
    y = 0
    highest = 0
    while x <= target[1] and y >= target[2]:
        x += velocity_x
        y += velocity_y
        highest = max(highest, y)
        if target[0] <= x <= target[1] and target[2] <= y <= target[3]: return highest
        velocity_x = max(velocity_x - 1, 0)
        velocity_y -= 1
    return -1


part_1_res = 0
part_2_res = 0

for velocity_x in range(1, target[1] + 1):
    # Going up, the probe comes back to y = 0 with the same speed, so a bigger velocity_y overshoots
    for velocity_y in range(target[2], -target[2] + 1):
        highest = launch(velocity_x, velocity_y)
        if highest != -1:
            part_1_res = max(part_1_res, highest)
            part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
