import sys
from functools import cache

def is_valid(sequence, combinations):
    clean_seq = [seq for seq in sequence.split(".") if seq != ""]

    if len(clean_seq) != len(combinations): return False

    for i, seq in enumerate(clean_seq):
        if len(seq) != combinations[i]:
            return False

    return True

def generate_combinations(s, result, current="", index=0):
    if index == len(s):
        result.append(current)
        return

    if s[index] == "?":
        generate_combinations(s, result, current + ".", index + 1)
        generate_combinations(s, result, current + "#", index + 1)
    else:
        generate_combinations(s, result, current + s[index], index + 1)


def count_arrangements(arrangement, combinations):
    # Dynamic programming: ways to place combinations[group:] in arrangement[pos:]
    @cache
    def count(pos, group):
        if pos >= len(arrangement):
            return 1 if group == len(combinations) else 0

        res = 0
        if arrangement[pos] != "#":  # This spring can be operational
            res += count(pos + 1, group)

        if arrangement[pos] != "." and group < len(combinations):  # A group can start here
            end = pos + combinations[group]
            fits = end <= len(arrangement) and "." not in arrangement[pos:end]
            if fits and (end == len(arrangement) or arrangement[end] != "#"):
                res += count(end + 1, group + 1)  # One operational spring after the group

        return res

    return count(0, 0)


file_content = open(sys.argv[1]).read().strip().splitlines()


# Brute force does not work for part 2 :(
part1_res = 0
part2_res = 0

count = 0
for line in file_content:
    arrangement = line.split(" ")[0]
    combinations = [int(num) for num in line.split(" ")[1].split(",")]
    results = []
    generate_combinations(arrangement, results)
    # print(f"combinations generated for line {count}: {len(results)}")
    for res in results:
        # print(f"\t{res}")
        if is_valid(res, combinations):
            part1_res += 1
    count += 1

    # Part 2: five copies of the row, joined by ?
    part2_res += count_arrangements("?".join([arrangement] * 5), combinations * 5)

print(f"Part 1 res: {part1_res}")
print(f"Part 2 res: {part2_res}")

