import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

rules_block, my_block, nearby_block = file_content.split("\n\n")

# rules[field] = (low 1, high 1, low 2, high 2)
rules = {}
for line in rules_block.splitlines():
    # e.g. "class: 1-3 or 5-7"
    field, ranges = line.split(": ")
    first, second = ranges.split(" or ")
    rules[field] = tuple(int(val) for val in first.split("-") + second.split("-"))

my_ticket = [int(val) for val in my_block.splitlines()[1].split(",")]
nearby_tickets = [[int(val) for val in line.split(",")] for line in nearby_block.splitlines()[1:]]


def fits(value: int, rule) -> bool:
    return rule[0] <= value <= rule[1] or rule[2] <= value <= rule[3]


valid_tickets = []
for ticket in nearby_tickets:
    invalid = [value for value in ticket if not any(fits(value, rule) for rule in rules.values())]
    part_1_res += sum(invalid)
    if not invalid:
        valid_tickets.append(ticket)

# Part 2: each field starts with the positions where all the tickets fit...
candidates = {}
for field, rule in rules.items():
    candidates[field] = {
        position for position in range(len(my_ticket))
        if all(fits(ticket[position], rule) for ticket in valid_tickets)
    }

# ...and a field with only one position left takes it from the others
positions = {}
while len(positions) < len(rules):
    for field, options in candidates.items():
        if len(options) == 1:
            position = options.pop()
            positions[field] = position
            for other in candidates.values():
                other.discard(position)

part_2_res = 1
for field, position in positions.items():
    if field.startswith("departure"):
        part_2_res *= my_ticket[position]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
