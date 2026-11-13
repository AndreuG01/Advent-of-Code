import sys

file_content = open(sys.argv[1]).read().splitlines()

polymer_template = file_content[0]
intersection_rules = dict([line.split(" -> ") for line in file_content[2:]])

# The polymer doubles each step, so only count how many times each pair appears
pair_occurrences = {}
for j in range(len(polymer_template) - 1):
    pair = polymer_template[j:j + 2]
    pair_occurrences[pair] = pair_occurrences.get(pair, 0) + 1


def score(pair_occurrences: dict) -> int:
    # Every letter is the first of a pair, except the last letter of the polymer, which never changes
    letter_occurrences = {polymer_template[-1]: 1}
    for pair, count in pair_occurrences.items():
        letter_occurrences[pair[0]] = letter_occurrences.get(pair[0], 0) + count
    return max(letter_occurrences.values()) - min(letter_occurrences.values())


for i in range(40):
    new_occurrences = {}
    for pair, count in pair_occurrences.items():
        inserted = intersection_rules[pair]
        for new_pair in [pair[0] + inserted, inserted + pair[1]]:
            new_occurrences[new_pair] = new_occurrences.get(new_pair, 0) + count
    pair_occurrences = new_occurrences
    if i == 9:
        part_1_res = score(pair_occurrences)

part_2_res = score(pair_occurrences)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
