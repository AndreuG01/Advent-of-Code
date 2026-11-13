import sys
import re
import heapq

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# e.g. "pos=<0,0,0>, r=4" -> (0, 0, 0, 4)
bots = [tuple(map(int, re.findall(r"-?\d+", line))) for line in file_content.splitlines()]

strongest = max(bots, key=lambda bot: bot[3])
part_1_res = sum(
    1 for bot in bots
    if sum(abs(bot[i] - strongest[i]) for i in range(3)) <= strongest[3]
)


def axis_distance(value: int, low: int, size: int) -> int:
    # Distance from a value to the range [low, low + size - 1]
    if value < low:
        return low - value
    if value > low + size - 1:
        return value - (low + size - 1)
    return 0


def bots_in_range(x: int, y: int, z: int, size: int) -> int:
    # Bots that reach at least one point of the cube
    count = 0
    for bx, by, bz, r in bots:
        if axis_distance(bx, x, size) + axis_distance(by, y, size) + axis_distance(bz, z, size) <= r:
            count += 1
    return count


def origin_distance(x: int, y: int, z: int, size: int) -> int:
    return axis_distance(0, x, size) + axis_distance(0, y, size) + axis_distance(0, z, size)


# A cube big enough for everything, split in 8 again and again. The queue
# always takes the cube that could hold the most bots, so the first single
# point to come out is the best one
size = 1
while size <= max(max(abs(v) for v in bot) for bot in bots):
    size *= 2
corner = -size
size *= 2

queue = [(-bots_in_range(corner, corner, corner, size), origin_distance(corner, corner, corner, size), size, corner, corner, corner)]
while queue:
    _, distance, size, x, y, z = heapq.heappop(queue)
    if size == 1:
        part_2_res = distance
        break

    half = size // 2
    for dx in (0, half):
        for dy in (0, half):
            for dz in (0, half):
                nx, ny, nz = x + dx, y + dy, z + dz
                heapq.heappush(queue, (-bots_in_range(nx, ny, nz, half), origin_distance(nx, ny, nz, half), half, nx, ny, nz))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
