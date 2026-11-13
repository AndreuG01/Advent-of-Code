import sys
import re

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


class Group:
    def __init__(self, army: str, line: str):
        self.army = army
        self.units, self.hp, self.damage, self.initiative = map(int, re.findall(r"\d+", line))
        self.damage_type = re.search(r"(\w+) damage", line).group(1)
        self.weak = set()
        self.immune = set()
        traits = re.search(r"\((.*)\)", line)
        if traits:
            for trait in traits.group(1).split("; "):
                kind, types = trait.split(" to ")
                if kind == "weak":
                    self.weak = set(types.split(", "))
                else:
                    self.immune = set(types.split(", "))

    def effective_power(self) -> int:
        return self.units * self.damage

    def damage_to(self, other) -> int:
        if self.damage_type in other.immune:
            return 0
        if self.damage_type in other.weak:
            return 2 * self.effective_power()
        return self.effective_power()


def read_groups(boost: int) -> list:
    groups = []
    for block in file_content.split("\n\n"):
        lines = block.splitlines()
        army = lines[0].rstrip(":")
        for line in lines[1:]:
            group = Group(army, line)
            if army == "Immune System":
                group.damage += boost
            groups.append(group)
    return groups


def fight(boost: int) -> tuple:
    # Returns (the winning army, or None if nobody can win, and its units left)
    groups = read_groups(boost)
    while len({group.army for group in groups}) == 2:
        # Target selection
        targets = {}
        chosen = set()
        for group in sorted(groups, key=lambda g: (-g.effective_power(), -g.initiative)):
            options = [
                other for other in groups
                if other.army != group.army and other not in chosen and group.damage_to(other) > 0
            ]
            if options:
                target = max(options, key=lambda o: (group.damage_to(o), o.effective_power(), o.initiative))
                targets[group] = target
                chosen.add(target)

        # Attacking
        killed = 0
        for group in sorted(groups, key=lambda g: -g.initiative):
            if group.units > 0 and group in targets:
                target = targets[group]
                losses = min(group.damage_to(target) // target.hp, target.units)
                target.units -= losses
                killed += losses

        # Neither side can hurt the other any more
        if killed == 0:
            return None, 0
        groups = [group for group in groups if group.units > 0]

    return groups[0].army, sum(group.units for group in groups)


_, part_1_res = fight(0)

boost = 1
while True:
    winner, units = fight(boost)
    if winner == "Immune System":
        part_2_res = units
        break
    boost += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
