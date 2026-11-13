import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# The chips part 1 asks about: the example uses other values
wanted = [2, 5] if "example" in sys.argv[1] else [17, 61]

chips = {"bot": defaultdict(list), "output": defaultdict(list)}
rules = {}
for line in file_content.splitlines():
    words = line.split(" ")
    if words[0] == "value":
        # e.g. "value 5 goes to bot 2"
        chips["bot"][int(words[5])].append(int(words[1]))
    else:
        # e.g. "bot 2 gives low to bot 1 and high to output 0"
        rules[int(words[1])] = ((words[5], int(words[6])), (words[10], int(words[11])))

# Only a bot holding two chips can act, and each bot does so exactly once
ready = [bot for bot, held in chips["bot"].items() if len(held) == 2]
while ready:
    bot = ready.pop()
    low, high = sorted(chips["bot"][bot])
    chips["bot"][bot] = []
    if [low, high] == wanted:
        part_1_res = bot

    for (kind, target), value in zip(rules[bot], [low, high]):
        chips[kind][target].append(value)
        if kind == "bot" and len(chips["bot"][target]) == 2:
            ready.append(target)

part_2_res = chips["output"][0][0] * chips["output"][1][0] * chips["output"][2][0]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
