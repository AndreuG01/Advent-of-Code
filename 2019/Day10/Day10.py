import sys
from math import atan2, gcd, pi

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

asteroids = []
for y, line in enumerate(file_content.splitlines()):
    for x, char in enumerate(line):
        if char == "#":
            asteroids.append((x, y))


def by_direction(station) -> dict:
    # Asteroids in the same direction hide each other: only the closest is visible
    directions = {}
    for asteroid in asteroids:
        if asteroid == station:
            continue
        dx = asteroid[0] - station[0]
        dy = asteroid[1] - station[1]
        divisor = gcd(dx, dy)
        directions.setdefault((dx // divisor, dy // divisor), []).append(asteroid)
    return directions


station = max(asteroids, key=lambda asteroid: len(by_direction(asteroid)))
directions = by_direction(station)
part_1_res = len(directions)


def clockwise_angle(direction) -> float:
    # 0 is straight up, and y grows downwards
    angle = atan2(direction[0], -direction[1])
    return angle if angle >= 0 else angle + 2 * pi


def distance(asteroid) -> int:
    return abs(asteroid[0] - station[0]) + abs(asteroid[1] - station[1])


# The n-th asteroid in a direction is vaporized on the n-th turn of the laser
vaporized = []
for direction, group in directions.items():
    for turn, asteroid in enumerate(sorted(group, key=distance)):
        vaporized.append((turn, clockwise_angle(direction), asteroid))
vaporized.sort()

if len(vaporized) >= 200:
    _, _, (x, y) = vaporized[199]
    part_2_res = x * 100 + y


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
