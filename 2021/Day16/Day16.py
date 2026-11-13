import sys
from math import prod

file_content = open(sys.argv[1]).read().splitlines()

GROUP_LENGTH = 5

bits = "".join([format(int(char, 16), "04b") for char in file_content[0]])
position = 0
version_sum = 0


def read_bits(amount: int) -> int:
    global position
    value = int(bits[position:position + amount], 2)
    position += amount
    return value


def read_literal() -> int:
    value = 0
    last_group = False
    while not last_group:
        last_group = read_bits(1) == 0
        value = value * 16 + read_bits(GROUP_LENGTH - 1)
    return value


def apply_operation(packet_id: int, values: list) -> int:
    if packet_id == 0: return sum(values)
    if packet_id == 1: return prod(values)
    if packet_id == 2: return min(values)
    if packet_id == 3: return max(values)
    if packet_id == 5: return int(values[0] > values[1])
    if packet_id == 6: return int(values[0] < values[1])
    return int(values[0] == values[1])


def read_packet() -> int:
    # Reads the packet at position, adding its version to version_sum, and returns its value
    global version_sum
    version_sum += read_bits(3)
    packet_id = read_bits(3)
    if packet_id == 4: return read_literal()

    values = []
    if read_bits(1) == 0:
        end = read_bits(15)
        end += position
        while position < end:
            values.append(read_packet())
    else:
        for _ in range(read_bits(11)):
            values.append(read_packet())
    return apply_operation(packet_id, values)


part_2_res = read_packet()
part_1_res = version_sum


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
