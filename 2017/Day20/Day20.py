import re
import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

particles = []
for line in file_content.splitlines():
    # e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
    values = [int(value) for value in re.findall(r"-?\d+", line)]
    particles.append((values[0:3], values[3:6], values[6:9]))


def manhattan(vector: list) -> int:
    return sum(abs(value) for value in vector)


# After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
# and compare distances. Comparing |a| alone is not enough: particles can tie.
def distance_after(index: int, ticks: int) -> int:
    position, velocity, acceleration = particles[index]
    return manhattan(
        [position[i] + velocity[i] * ticks + acceleration[i] * ticks * (ticks + 1) // 2 for i in range(3)]
    )


part_1_res = min(range(len(particles)), key=lambda index: distance_after(index, 1_000_000))

# Part 2: tick until collisions are long over
alive = [(position[:], velocity[:], acceleration) for position, velocity, acceleration in particles]
for _ in range(1000):
    places = {}
    for position, velocity, acceleration in alive:
        for i in range(3):
            velocity[i] += acceleration[i]
            position[i] += velocity[i]
        places[tuple(position)] = places.get(tuple(position), 0) + 1
    alive = [particle for particle in alive if places[tuple(particle[0])] == 1]

part_2_res = len(alive)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
