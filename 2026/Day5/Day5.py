import sys
from itertools import chain, product

file_content = open(sys.argv[1]).read().split()
print(file_content)

# Every sequence of at most 3 button presses: buttons can repeat and order matters
combos = list(chain.from_iterable(product(file_content, repeat=k) for k in range(0, 4)))



part_1_res = 0
part_2_res = 0


def press(value, button) -> int:
    button = button[1:-1]  # remove the [ ]
    if button == "oct": return int(format(value, "o"))
    if button == "bksp": return value // 10
    if button.startswith("*"): return value * int(button[1:])
    if button.startswith("/"): return value // int(button[1:])
    if "->" in button:
        a, b = button.split("->")
        return int(str(value).replace(a, b))
    # [A]: append A, or replace the 0
    return int(button) if value == 0 else int(str(value) + button)


reachable = set()
for combo in combos:
    value = 0
    for button in combo:
        value = press(value, button)
    reachable.add(value)
part_1_res = sum(reachable)


# Part 2: any number of presses, but the screen shows at most 4 digits, so a
# button that would go over 9999 does nothing. Search every value reachable from 0
reachable = {0}
to_visit = [0]
while to_visit:
    value = to_visit.pop()
    for button in file_content:
        new_value = press(value, button)
        if new_value <= 9999 and new_value not in reachable:
            reachable.add(new_value)
            to_visit.append(new_value)
part_2_res = sum(reachable)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
