import sys
import re

file_content = open(sys.argv[1]).read().strip()


class Monkey:
    def __init__(self, text):
        lines = text.splitlines()
        self.items = [int(num) for num in re.findall(r"[0-9]+", lines[1])]
        self.operation = lines[2].split("= ")[1].split(" ")
        self.divisible_test = int(lines[3].split(" ")[-1])
        self.true_dest = int(lines[4].split(" ")[-1])
        self.false_dest = int(lines[5].split(" ")[-1])
        self.inspect_items = 0

    def compute_level(self, worry_level: int) -> int:
        one = worry_level if self.operation[0] == "old" else int(self.operation[0])
        two = worry_level if self.operation[2] == "old" else int(self.operation[2])
        return one + two if self.operation[1] == "+" else one * two


def compute_monkeys(part_a: bool) -> int:
    monkeys = [Monkey(text) for text in file_content.split("\n\n")]
    mod = 1
    for monkey in monkeys:
        mod *= monkey.divisible_test

    for _ in range(20 if part_a else 10000):
        for monkey in monkeys:
            for item in monkey.items:
                worry_level = monkey.compute_level(item)
                if part_a: worry_level //= 3
                else: worry_level %= mod

                if worry_level % monkey.divisible_test == 0:
                    monkeys[monkey.true_dest].items.append(worry_level)
                else:
                    monkeys[monkey.false_dest].items.append(worry_level)
                monkey.inspect_items += 1
            monkey.items = []

    inspected = sorted([monkey.inspect_items for monkey in monkeys])
    return inspected[-1] * inspected[-2]


part_1_res = compute_monkeys(True)
part_2_res = compute_monkeys(False)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
