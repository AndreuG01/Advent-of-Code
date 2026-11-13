import sys
import re

file_content = open(sys.argv[1]).read().splitlines()


def overlap(cuboid: tuple, other: tuple):
    # The overlap with other, with the opposite sign of cuboid, or None if they don't touch
    x1, x2 = max(cuboid[0], other[0]), min(cuboid[1], other[1])
    y1, y2 = max(cuboid[2], other[2]), min(cuboid[3], other[3])
    z1, z2 = max(cuboid[4], other[4]), min(cuboid[5], other[5])
    if x1 > x2 or y1 > y2 or z1 > z2: return None
    return (x1, x2, y1, y2, z1, z2, -cuboid[6])


def volume(cuboid: tuple) -> int:
    x1, x2, y1, y2, z1, z2, sign = cuboid
    return sign * (x2 - x1 + 1) * (y2 - y1 + 1) * (z2 - z1 + 1)


def reboot(only_small: bool) -> int:
    # Every step cancels what it overlaps by adding the overlap with the opposite sign.
    # The cubes that are on is then the sum of all the signed volumes.
    cuboids = []
    for line in file_content:
        step = (*[int(num) for num in re.findall(r"-?\d+", line)], 1)
        if only_small and not all([-50 <= coordinate <= 50 for coordinate in step[:6]]): continue

        added = []
        for cuboid in cuboids:
            common = overlap(cuboid, step)
            if common is not None: added.append(common)
        if line.startswith("on"): added.append(step)
        cuboids += added

    return sum([volume(cuboid) for cuboid in cuboids])


part_1_res = reboot(True)
part_2_res = reboot(False)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
