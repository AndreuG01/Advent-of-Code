import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

layers = []
for line in file_content.splitlines():
    depth, scan_range = line.split(": ")
    layers.append((int(depth), int(scan_range)))


def caught(depth: int, scan_range: int, delay: int) -> bool:
    # A scanner is back at the top every 2 * (range - 1) picoseconds
    return (depth + delay) % (2 * (scan_range - 1)) == 0


for depth, scan_range in layers:
    if caught(depth, scan_range, 0):
        part_1_res += depth * scan_range

while any(caught(depth, scan_range, part_2_res) for depth, scan_range in layers):
    part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
