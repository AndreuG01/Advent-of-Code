import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()
earliest = int(lines[0])
# (position in the list, bus ID), ignoring the buses out of service
buses = [(i, int(bus)) for i, bus in enumerate(lines[1].split(",")) if bus != "x"]

best_wait = None
for _, bus in buses:
    wait = -earliest % bus
    if best_wait is None or wait < best_wait:
        best_wait = wait
        part_1_res = bus * wait

# Part 2: once a timestamp works for some buses, it works again every lcm of them
# (the IDs are prime, so their product), so each new bus is found jumping by that step
step = 1
for position, bus in buses:
    while (part_2_res + position) % bus != 0:
        part_2_res += step
    step *= bus


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
