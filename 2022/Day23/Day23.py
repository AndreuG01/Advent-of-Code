import sys

file_content = open(sys.argv[1]).read().splitlines()

elves = {(row, column) for row, line in enumerate(file_content) for column, char in enumerate(line) if char == "#"}

# N, S, W, E, each with the three positions it needs free
DIRECTIONS = [
    [(-1, -1), (-1, 0), (-1, 1)],
    [(1, -1), (1, 0), (1, 1)],
    [(-1, -1), (0, -1), (1, -1)],
    [(-1, 1), (0, 1), (1, 1)],
]
AROUND = [(i, j) for i in [-1, 0, 1] for j in [-1, 0, 1] if i != 0 or j != 0]


def play_round(round_num: int) -> bool:
    # Plays one round. Returns if any elf moved.
    proposals = {}
    for row, column in elves:
        if not any([(row + i, column + j) in elves for i, j in AROUND]):
            continue

        for k in range(4):
            direction = DIRECTIONS[(round_num + k) % 4]
            if not any([(row + i, column + j) in elves for i, j in direction]):
                target = (row + direction[1][0], column + direction[1][1])
                proposals.setdefault(target, []).append((row, column))
                break

    moved = False
    for target, candidates in proposals.items():
        if len(candidates) == 1:
            elves.remove(candidates[0])
            elves.add(target)
            moved = True
    return moved


part_1_res = 0
round_num = 0
while play_round(round_num):
    round_num += 1
    if round_num == 10:
        rows = [elf[0] for elf in elves]
        columns = [elf[1] for elf in elves]
        part_1_res = (max(rows) - min(rows) + 1) * (max(columns) - min(columns) + 1) - len(elves)

part_2_res = round_num + 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
