import sys

file_content = open(sys.argv[1]).read().splitlines()


def read_scanners() -> list:
    scanners = []
    for line in file_content:
        if line.startswith("---"):
            scanners.append([])
        elif line != "":
            scanners[-1].append(tuple([int(num) for num in line.split(",")]))
    return scanners


def all_rotations() -> list:
    # The 24 rotations: (axis for x, axis for y, axis for z, sign for x, sign for y, sign for z)
    rotations = []
    orders = [(0, 1, 2), (1, 2, 0), (2, 0, 1), (0, 2, 1), (2, 1, 0), (1, 0, 2)]
    for i, order in enumerate(orders):
        order_sign = 1 if i < 3 else -1  # the last 3 orders swap two axes, which mirrors the space
        for sign_x in [1, -1]:
            for sign_y in [1, -1]:
                for sign_z in [1, -1]:
                    if order_sign * sign_x * sign_y * sign_z == 1:  # skip the mirrored ones
                        rotations.append((*order, sign_x, sign_y, sign_z))
    return rotations


def rotate(beacons: list, rotation: tuple) -> list:
    a, b, c, sign_x, sign_y, sign_z = rotation
    return [(beacon[a] * sign_x, beacon[b] * sign_y, beacon[c] * sign_z) for beacon in beacons]


def find_offset(known: list, rotated: list):
    # If 12 beacons match, returns the position of the second scanner seen from the first one
    offsets = {}
    for x1, y1, z1 in known:
        for x2, y2, z2 in rotated:
            offset = (x1 - x2, y1 - y2, z1 - z2)
            offsets[offset] = offsets.get(offset, 0) + 1
            if offsets[offset] >= 12: return offset
    return None


scanners = read_scanners()
rotations = all_rotations()

# Put every scanner in the coordinates of scanner 0
positions = [(0, 0, 0)]
aligned = [scanners[0]]
pending = scanners[1:]

current = 0
while current < len(aligned):
    for scanner in list(pending):
        for rotation in rotations:
            rotated = rotate(scanner, rotation)
            offset = find_offset(aligned[current], rotated)
            if offset is not None:
                aligned.append([(x + offset[0], y + offset[1], z + offset[2]) for x, y, z in rotated])
                positions.append(offset)
                pending.remove(scanner)
                break
    current += 1

part_1_res = len(set([beacon for beacons in aligned for beacon in beacons]))
part_2_res = max([sum([abs(a - b) for a, b in zip(first, second)]) for first in positions for second in positions])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
