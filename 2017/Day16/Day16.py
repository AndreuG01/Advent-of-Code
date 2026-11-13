import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

moves = file_content.split(",")

# The example dances with five programs instead of sixteen
size = 5 if "example" in sys.argv[1] else 16


def dance(programs: list) -> list:
    for move in moves:
        if move[0] == "s":
            spin = int(move[1:])
            programs = programs[-spin:] + programs[:-spin]
        elif move[0] == "x":
            a, b = [int(position) for position in move[1:].split("/")]
            programs[a], programs[b] = programs[b], programs[a]
        else:
            a, b = [programs.index(name) for name in move[1:].split("/")]
            programs[a], programs[b] = programs[b], programs[a]
    return programs


start = [chr(ord("a") + i) for i in range(size)]
part_1_res = "".join(dance(start[:]))

# The dance repeats after a few rounds, so a billion dances need only the remainder
orders = []
programs = start[:]
while "".join(programs) not in orders:
    orders.append("".join(programs))
    programs = dance(programs)
part_2_res = orders[1_000_000_000 % len(orders)]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
