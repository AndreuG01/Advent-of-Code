import sys

jets = open(sys.argv[1]).read().strip()

WIDE = 7
PROFILE_ROWS = 32

# Each rock as its cells, from its bottom left corner
ROCKS = [
    [(0, 0), (1, 0), (2, 0), (3, 0)],
    [(1, 0), (0, 1), (1, 1), (2, 1), (1, 2)],
    [(0, 0), (1, 0), (2, 0), (2, 1), (2, 2)],
    [(0, 0), (0, 1), (0, 2), (0, 3)],
    [(0, 0), (1, 0), (0, 1), (1, 1)],
]


def fits(rock, x, y, chamber) -> bool:
    for cell_x, cell_y in rock:
        cell_x += x
        cell_y += y
        if cell_x < 0 or cell_x >= WIDE or cell_y < 0: return False
        if cell_y < len(chamber) and chamber[cell_y] & (1 << cell_x): return False
    return True


def tower_height(total_rocks: int) -> int:
    chamber = []  # every row is a bitmask of its cells
    seen = {}
    rock_num = 0
    skipped_height = 0
    jet = 0

    while rock_num < total_rocks:
        rock = ROCKS[rock_num % 5]
        x, y = 2, len(chamber) + 3
        while True:
            push = 1 if jets[jet] == ">" else -1
            jet = (jet + 1) % len(jets)
            if fits(rock, x + push, y, chamber): x += push
            if not fits(rock, x, y - 1, chamber): break
            y -= 1
        for cell_x, cell_y in rock:
            while len(chamber) <= y + cell_y:
                chamber.append(0)
            chamber[y + cell_y] |= 1 << (x + cell_x)
        rock_num += 1

        # Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
        if skipped_height == 0 and len(chamber) >= PROFILE_ROWS:
            key = (rock_num % 5, jet, tuple(chamber[-PROFILE_ROWS:]))
            if key in seen:
                cycle_rocks = rock_num - seen[key][0]
                cycle_height = len(chamber) - seen[key][1]
                cycles = (total_rocks - rock_num) // cycle_rocks
                rock_num += cycles * cycle_rocks
                skipped_height = cycles * cycle_height
            else:
                seen[key] = (rock_num, len(chamber))
    return len(chamber) + skipped_height


part_1_res = tower_height(2022)
part_2_res = tower_height(1000000000000)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
