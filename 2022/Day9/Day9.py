import sys

file_content = open(sys.argv[1]).read().splitlines()

moves = [(line.split(" ")[0], int(line.split(" ")[1])) for line in file_content]


def sign(n: int) -> int:
    return (n > 0) - (n < 0)


def follow(head, tail):
    # Moves tail one step towards head, if they are no longer touching
    dx = head[0] - tail[0]
    dy = head[1] - tail[1]
    if abs(dx) > 1 or abs(dy) > 1:
        tail[0] += sign(dx)
        tail[1] += sign(dy)


def simulate(num_knots: int) -> int:
    positions = [[0, 0] for _ in range(num_knots)]
    tail_pos = {(0, 0)}

    for direction, steps in moves:
        for _ in range(steps):
            if direction == "U": positions[0][1] += 1
            elif direction == "D": positions[0][1] -= 1
            elif direction == "R": positions[0][0] += 1
            else: positions[0][0] -= 1

            for j in range(1, num_knots):
                follow(positions[j - 1], positions[j])
            tail_pos.add(tuple(positions[-1]))
    return len(tail_pos)


part_1_res = simulate(2)
part_2_res = simulate(10)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
