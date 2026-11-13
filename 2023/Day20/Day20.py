import sys
from collections import deque
from math import lcm

file_content = open(sys.argv[1]).read().strip().splitlines()

part_1_res = 0
part_2_res = 0

types = {}  # name -> "%", "&" or "b"
destinations = {}
for line in file_content:
    name, targets = line.split(" -> ")
    if name == "broadcaster":
        types[name] = "b"
    else:
        types[name[1:]] = name[0]
        name = name[1:]
    destinations[name] = targets.split(", ")

flip_flops = {name: False for name in types if types[name] == "%"}
memory = {name: {} for name in types if types[name] == "&"}
for name, targets in destinations.items():
    for target in targets:
        if target in memory:
            memory[target][name] = False


# rx is fed by a single conjunction: it gets a low pulse when all the inputs of that
# conjunction send a high pulse at once. Each input does so with its own period
feeder = next((name for name, targets in destinations.items() if "rx" in targets), None)
first_high = {}  # input of the feeder -> first button press in which it sends a high pulse


def push_button(press):
    # Returns the number of low and high pulses sent
    low, high = 0, 0
    queue = deque([("button", "broadcaster", False)])
    while queue:
        source, name, pulse = queue.popleft()
        if pulse:
            high += 1
            if name == feeder and source not in first_high:
                first_high[source] = press
        else:
            low += 1

        if name not in types:
            continue  # An untyped module, like output

        if types[name] == "b":
            new_pulse = pulse
        elif types[name] == "%":
            if pulse:
                continue
            flip_flops[name] = not flip_flops[name]
            new_pulse = flip_flops[name]
        else:
            memory[name][source] = pulse
            new_pulse = not all(memory[name].values())

        for target in destinations[name]:
            queue.append((name, target, new_pulse))

    return low, high


total_low, total_high = 0, 0
for press in range(1, 1001):
    low, high = push_button(press)
    total_low += low
    total_high += high

part_1_res = total_low * total_high

# The examples have no rx module
if feeder is not None:
    press = 1000
    while len(first_high) < len(memory[feeder]):
        press += 1
        push_button(press)
    part_2_res = lcm(*first_high.values())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
