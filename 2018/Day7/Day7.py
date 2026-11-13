import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

# requirements[step] = the steps that must finish before it
requirements = defaultdict(set)
steps = set()
for line in file_content.splitlines():
    words = line.split(" ")
    before, after = words[1], words[7]
    requirements[after].add(before)
    steps.update([before, after])


def available(done, started) -> list:
    return sorted(s for s in steps if s not in started and requirements[s] <= done)


order = []
while len(order) < len(steps):
    order.append(available(set(order), set(order))[0])
part_1_res = "".join(order)

# The example has fewer workers and shorter steps than the real input
workers, base_time = (2, 0) if "example" in sys.argv[1] else (5, 60)

done = set()
started = set()
running = {}  # step -> second it ends
second = 0
while len(done) < len(steps):
    for step in available(done, started):
        if len(running) < workers:
            running[step] = second + base_time + ord(step) - ord("A") + 1
            started.add(step)

    # Jump to the moment the next step ends
    second = min(running.values())
    for step in [s for s, end in running.items() if end == second]:
        del running[step]
        done.add(step)
part_2_res = second


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
