import sys
import re

file_content = open(sys.argv[1]).read().splitlines()

index = {}
flows = []
tunnels = []
for line in file_content:
    names = re.findall(r"[A-Z]{2}", line)
    index[names[0]] = len(flows)
    flows.append(int(re.findall(r"[0-9]+", line)[0]))
    tunnels.append(names[1:])

# Floyd-Warshall: time from every valve to every other one
n = len(flows)
dist = [[1000000] * n for _ in range(n)]
for i in range(n):
    dist[i][i] = 0
    for name in tunnels[i]:
        dist[i][index[name]] = 1
for k in range(n):
    for i in range(n):
        for j in range(n):
            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])

useful = [i for i in range(n) if flows[i] > 0]  # the valves with flow


def search(valve, time_left, opened, pressure, best):
    # Tries every order of opening valves, keeping the best pressure for each set of opened valves
    best[opened] = max(best.get(opened, 0), pressure)
    for i, target in enumerate(useful):
        if opened & (1 << i): continue
        remaining = time_left - dist[valve][target] - 1
        if remaining <= 0: continue
        search(target, remaining, opened | (1 << i), pressure + remaining * flows[target], best)


best_alone = {}
search(index["AA"], 30, 0, 0, best_alone)
part_1_res = max(best_alone.values())

# Part 2: you and the elephant open different valves, so look for two sets with nothing in common
best_pair = {}
search(index["AA"], 26, 0, 0, best_pair)
options = list(best_pair.items())
part_2_res = 0
for i in range(len(options)):
    for j in range(i, len(options)):
        if options[i][0] & options[j][0] == 0:
            part_2_res = max(part_2_res, options[i][1] + options[j][1])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
