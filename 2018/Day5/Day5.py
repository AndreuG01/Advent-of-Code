import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def react(polymer) -> int:
    # Same letter, opposite case: their codes differ by exactly 32
    stack = []
    for unit in polymer:
        if stack and abs(ord(stack[-1]) - ord(unit)) == 32:
            stack.pop()
        else:
            stack.append(unit)
    return len(stack)


part_1_res = react(file_content)

part_2_res = min(
    react(unit for unit in file_content if unit.lower() != letter)
    for letter in set(file_content.lower())
)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
