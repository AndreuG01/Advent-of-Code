import sys

file_content = open(sys.argv[1]).read().splitlines()

monkeys = {}
for line in file_content:
    name, job = line.split(": ")
    monkeys[name] = job.split(" ")


def evaluate(name: str) -> int:
    job = monkeys[name]
    if len(job) == 1:
        return int(job[0])
    left = evaluate(job[0])
    right = evaluate(job[2])
    if job[1] == "+": return left + right
    if job[1] == "-": return left - right
    if job[1] == "*": return left * right
    return left // right


def depends_on_human(name: str) -> bool:
    if name == "humn": return True
    job = monkeys[name]
    if len(job) == 1: return False
    return depends_on_human(job[0]) or depends_on_human(job[2])


def solve_human(name: str, target: int) -> int:
    # Goes down the side with humn, undoing each operation so that name gives target
    if name == "humn": return target
    left_name, op, right_name = monkeys[name]
    if depends_on_human(left_name):
        right = evaluate(right_name)
        if op == "+": return solve_human(left_name, target - right)
        if op == "-": return solve_human(left_name, target + right)
        if op == "*": return solve_human(left_name, target // right)
        return solve_human(left_name, target * right)
    left = evaluate(left_name)
    if op == "+": return solve_human(right_name, target - left)
    if op == "-": return solve_human(right_name, left - target)
    if op == "*": return solve_human(right_name, target // left)
    return solve_human(right_name, left // target)


part_1_res = evaluate("root")

root_left, _, root_right = monkeys["root"]
if depends_on_human(root_left):
    part_2_res = solve_human(root_left, evaluate(root_right))
else:
    part_2_res = solve_human(root_right, evaluate(root_left))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
