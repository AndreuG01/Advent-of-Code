import sys
import re
from math import gcd

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

positions = [[int(value) for value in re.findall(r"-?\d+", line)] for line in file_content.splitlines()]
velocities = [[0, 0, 0] for _ in positions]


def step_axis(position: list[int], velocity: list[int]):
    for i in range(len(position)):
        for j in range(len(position)):
            if position[i] < position[j]:
                velocity[i] += 1
            elif position[i] > position[j]:
                velocity[i] -= 1
    for i in range(len(position)):
        position[i] += velocity[i]


def energy(positions, velocities) -> int:
    total = 0
    for position, velocity in zip(positions, velocities):
        total += sum(abs(value) for value in position) * sum(abs(value) for value in velocity)
    return total


def axis_period(axis: int) -> int:
    # Every step can be undone, so the first repeated state is the initial one
    position = [moon[axis] for moon in positions]
    velocity = [0] * len(position)
    start = position.copy()
    steps = 0
    while True:
        step_axis(position, velocity)
        steps += 1
        if position == start and not any(velocity):
            return steps


# The axes don't depend on each other
moved = [moon.copy() for moon in positions]
for axis in range(3):
    position = [moon[axis] for moon in moved]
    velocity = [moon[axis] for moon in velocities]
    for _ in range(1000):
        step_axis(position, velocity)
    for i in range(len(moved)):
        moved[i][axis] = position[i]
        velocities[i][axis] = velocity[i]
part_1_res = energy(moved, velocities)

part_2_res = 1
for axis in range(3):
    period = axis_period(axis)
    part_2_res = part_2_res * period // gcd(part_2_res, period)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
