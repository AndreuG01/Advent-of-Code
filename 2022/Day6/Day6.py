import sys

file_content = open(sys.argv[1]).read().splitlines()


def find_marker(s: str, size: int) -> int:
    for i in range(len(s) - size):
        if len(set(s[i:i + size])) == size:
            return i + size
    return 0


# The example has several signals, one per line
for line in file_content:
    print(f"Part 1 res: {find_marker(line, 4)}")
    print(f"Part 2 res: {find_marker(line, 14)}")
