import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

adapters = sorted(int(line) for line in file_content.splitlines())
adapters = [0] + adapters + [adapters[-1] + 3]  # the outlet and the device

differences = [adapters[i] - adapters[i - 1] for i in range(1, len(adapters))]
part_1_res = differences.count(1) * differences.count(3)

# Part 2: the ways to reach an adapter are the sum of the ways to reach
# the adapters up to 3 jolts below it
ways = {0: 1}
for adapter in adapters[1:]:
    ways[adapter] = sum(ways.get(adapter - step, 0) for step in [1, 2, 3])
part_2_res = ways[adapters[-1]]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
