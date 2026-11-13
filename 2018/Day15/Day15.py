import sys
from collections import deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()

# Positions are (row, column), so comparing them is comparing in reading order
ADJACENT = [(-1, 0), (0, -1), (0, 1), (1, 0)]  # also in reading order


def neighbours(pos: tuple) -> list:
    return [(pos[0] + dr, pos[1] + dc) for dr, dc in ADJACENT]


class Unit:
    def __init__(self, kind: str, pos: tuple, attack: int):
        self.kind = kind
        self.pos = pos
        self.attack = attack
        self.hp = 200


def distances_from(start: tuple, blocked: set) -> dict:
    distances = {start: 0}
    queue = deque([start])
    while queue:
        curr = queue.popleft()
        for pos in neighbours(curr):
            if pos not in blocked and pos not in distances:
                distances[pos] = distances[curr] + 1
                queue.append(pos)
    return distances


def move(unit: Unit, enemies: list, walls: set, occupied: set):
    if any(enemy.pos in neighbours(unit.pos) for enemy in enemies):
        return

    blocked = walls | occupied
    in_range = {pos for enemy in enemies for pos in neighbours(enemy.pos) if pos not in blocked}

    distances = distances_from(unit.pos, blocked)
    reachable = [pos for pos in in_range if pos in distances]
    if not reachable:
        return

    # Nearest square, the first in reading order if tied
    chosen = min(reachable, key=lambda pos: (distances[pos], pos))

    # The first step in reading order among those on a shortest path
    back = distances_from(chosen, blocked)
    steps = [pos for pos in neighbours(unit.pos) if pos in back]
    step = min(steps, key=lambda pos: (back[pos], pos))

    occupied.remove(unit.pos)
    occupied.add(step)
    unit.pos = step


def battle(elf_attack: int) -> tuple:
    # Returns (outcome, whether any elf died)
    walls = set()
    units = []
    for r, line in enumerate(lines):
        for c, cell in enumerate(line):
            if cell == "#":
                walls.add((r, c))
            elif cell == "E":
                units.append(Unit("E", (r, c), elf_attack))
            elif cell == "G":
                units.append(Unit("G", (r, c), 3))
    num_elves = sum(1 for unit in units if unit.kind == "E")

    rounds = 0
    while True:
        units.sort(key=lambda unit: unit.pos)
        occupied = {unit.pos for unit in units}

        for unit in units:
            if unit.hp <= 0:
                continue

            enemies = [other for other in units if other.kind != unit.kind and other.hp > 0]
            if not enemies:
                alive = [other for other in units if other.hp > 0]
                elf_died = sum(1 for other in alive if other.kind == "E") < num_elves
                return rounds * sum(other.hp for other in alive), elf_died

            move(unit, enemies, walls, occupied)

            around = neighbours(unit.pos)
            targets = [enemy for enemy in enemies if enemy.pos in around]
            if targets:
                target = min(targets, key=lambda enemy: (enemy.hp, enemy.pos))
                target.hp -= unit.attack
                if target.hp <= 0:
                    occupied.remove(target.pos)

        units = [unit for unit in units if unit.hp > 0]
        rounds += 1


part_1_res, _ = battle(3)

# The lowest attack power that lets the elves win without losses
elf_attack = 4
while True:
    outcome, elf_died = battle(elf_attack)
    if not elf_died:
        part_2_res = outcome
        break
    elf_attack += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
