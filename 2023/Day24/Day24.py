import sys

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

hailstones = []
for line in file_content:
    position, velocity = line.split(" @ ")
    hailstones.append([int(num) for num in position.split(", ")] + [int(num) for num in velocity.split(", ")])

# The example uses a smaller test area
if "example" in sys.argv[1]:
    area_min, area_max = 7, 27
else:
    area_min, area_max = 200000000000000, 400000000000000

for i in range(len(hailstones)):
    for j in range(i + 1, len(hailstones)):
        px1, py1, _, vx1, vy1, _ = hailstones[i]
        px2, py2, _, vx2, vy2, _ = hailstones[j]

        determinant = vx1 * vy2 - vy1 * vx2
        if determinant == 0:
            continue  # Parallel paths

        # Times at which each hailstone goes through the crossing point
        time_1 = ((px2 - px1) * vy2 - (py2 - py1) * vx2) / determinant
        time_2 = ((px2 - px1) * vy1 - (py2 - py1) * vx1) / determinant
        if time_1 < 0 or time_2 < 0:
            continue  # The crossing is in the past

        x = px1 + time_1 * vx1
        y = py1 + time_1 * vy1
        if area_min <= x <= area_max and area_min <= y <= area_max:
            part_1_res += 1


def throw_position():
    # From the rock's point of view it stands still and every hailstone flies
    # straight at it. So, for the right velocity, all the hailstones cross at the
    # same point in the x-y plane. Velocities are small, so try all of them
    limit = 500
    px1, py1, pz1, vx1, vy1, vz1 = hailstones[0]
    px2, py2, pz2, vx2, vy2, vz2 = hailstones[1]
    for rock_vx in range(-limit, limit + 1):
        for rock_vy in range(-limit, limit + 1):
            dx1, dy1 = vx1 - rock_vx, vy1 - rock_vy
            dx2, dy2 = vx2 - rock_vx, vy2 - rock_vy
            determinant = dx1 * dy2 - dy1 * dx2
            if determinant == 0:
                continue

            numerator_1 = (px2 - px1) * dy2 - (py2 - py1) * dx2
            numerator_2 = (px2 - px1) * dy1 - (py2 - py1) * dx1
            if numerator_1 % determinant != 0 or numerator_2 % determinant != 0:
                continue
            time_1 = numerator_1 // determinant
            time_2 = numerator_2 // determinant
            if time_1 < 0 or time_2 < 0 or time_1 == time_2:
                continue

            x = px1 + time_1 * dx1
            y = py1 + time_1 * dy1
            if all((x - px) * (vy - rock_vy) == (y - py) * (vx - rock_vx) for px, py, _, vx, vy, _ in hailstones):
                # Both hailstones are hit, which gives the velocity in z
                rock_vz = (pz1 + time_1 * vz1 - pz2 - time_2 * vz2) // (time_1 - time_2)
                z = pz1 + time_1 * (vz1 - rock_vz)
                return x + y + z


part_2_res = throw_position()


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
