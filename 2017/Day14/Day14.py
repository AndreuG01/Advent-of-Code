import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def knot_hash(text: str) -> int:
    lengths = [ord(char) for char in text] + [17, 31, 73, 47, 23]
    marks = list(range(256))
    position = 0
    skip = 0
    for _ in range(64):
        for length in lengths:
            for i in range(length // 2):
                a = (position + i) % 256
                b = (position + length - 1 - i) % 256
                marks[a], marks[b] = marks[b], marks[a]
            position = (position + length + skip) % 256
            skip += 1

    # The 16 dense numbers, as one 128 bit value
    bits = 0
    for block in range(0, 256, 16):
        dense = 0
        for mark in marks[block:block + 16]:
            dense ^= mark
        bits = bits << 8 | dense
    return bits


rows = [f"{knot_hash(f'{file_content}-{row}'):0128b}" for row in range(128)]
part_1_res = sum(row.count("1") for row in rows)

# Every used square that is still unseen starts a new region
seen = set()
for row in range(128):
    for col in range(128):
        if rows[row][col] == "0" or (row, col) in seen:
            continue
        part_2_res += 1
        seen.add((row, col))
        pending = [(row, col)]
        while pending:
            r, c = pending.pop()
            for next_r, next_c in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if 0 <= next_r < 128 and 0 <= next_c < 128:
                    if rows[next_r][next_c] == "1" and (next_r, next_c) not in seen:
                        seen.add((next_r, next_c))
                        pending.append((next_r, next_c))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
