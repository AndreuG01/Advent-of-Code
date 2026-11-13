import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

numbers = [int(number) for number in file_content.split(" ")]


def read_node(pos: int) -> tuple:
    # Returns (position after the node, sum of its metadata, value of the node)
    num_children, num_metadata = numbers[pos], numbers[pos + 1]
    pos += 2

    metadata_sum = 0
    child_values = []
    for _ in range(num_children):
        pos, child_sum, child_value = read_node(pos)
        metadata_sum += child_sum
        child_values.append(child_value)

    metadata = numbers[pos:pos + num_metadata]
    metadata_sum += sum(metadata)

    if num_children == 0:
        value = sum(metadata)
    else:
        # Metadata entries are 1-based indexes; the ones out of range count as 0
        value = sum(child_values[m - 1] for m in metadata if 1 <= m <= num_children)

    return pos + num_metadata, metadata_sum, value


_, part_1_res, part_2_res = read_node(0)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
