import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def knot_round(marks: list, lengths: list, position: int, skip: int) -> tuple:
    size = len(marks)
    for length in lengths:
        for i in range(length // 2):
            a = (position + i) % size
            b = (position + length - 1 - i) % size
            marks[a], marks[b] = marks[b], marks[a]
        position = (position + length + skip) % size
        skip += 1
    return position, skip


# The example uses a list of 5 marks instead of 256
size = 5 if "example" in sys.argv[1] else 256

marks = list(range(size))
knot_round(marks, [int(value) for value in file_content.split(",")], 0, 0)
part_1_res = marks[0] * marks[1]


def knot_hash(text: str) -> str:
    lengths = [ord(char) for char in text] + [17, 31, 73, 47, 23]
    marks = list(range(256))
    position = 0
    skip = 0
    for _ in range(64):
        position, skip = knot_round(marks, lengths, position, skip)

    hash_text = ""
    for block in range(0, 256, 16):
        dense = 0
        for mark in marks[block:block + 16]:
            dense ^= mark
        hash_text += f"{dense:02x}"
    return hash_text


part_2_res = knot_hash(file_content)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
