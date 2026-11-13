import sys

file_content = open(sys.argv[1]).read().split()


def priority(repeated: str) -> int:
    if "a" <= repeated <= "z":
        return ord(repeated) - ord("a") + 1
    return ord(repeated) - ord("A") + 1 + 26


part_1_res = 0
part_2_res = 0

for s in file_content:
    length = len(s)
    c1 = s[:length // 2]
    c2 = s[length // 2:]
    part_1_res += priority((set(c1) & set(c2)).pop())

for i in range(0, len(file_content), 3):
    s1, s2, s3 = file_content[i:i + 3]
    part_2_res += priority((set(s1) & set(s2) & set(s3)).pop())


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
