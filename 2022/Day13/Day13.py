import sys
import json

file_content = open(sys.argv[1]).read().split()

packets = [json.loads(line) for line in file_content]


def compare(a, b) -> int:
    # Negative if a goes first, positive if b goes first, 0 if they are the same
    if isinstance(a, int) and isinstance(b, int):
        return a - b
    if isinstance(a, int):
        return compare([a], b)
    if isinstance(b, int):
        return compare(a, [b])
    for item_a, item_b in zip(a, b):
        res = compare(item_a, item_b)
        if res != 0:
            return res
    return len(a) - len(b)


part_1_res = 0
for i in range(0, len(packets) - 1, 2):
    if compare(packets[i], packets[i + 1]) < 0:
        part_1_res += i // 2 + 1

# No need to sort: a divider's position is how many packets go before it
position_1 = 1 + len([packet for packet in packets if compare(packet, [[2]]) < 0])
position_2 = 2 + len([packet for packet in packets if compare(packet, [[6]]) < 0])
part_2_res = position_1 * position_2


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
