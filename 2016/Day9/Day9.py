import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def decompressed_length(text, recursive) -> int:
    # Only the length is needed: the decompressed text itself would be too big
    length = 0
    i = 0
    while i < len(text):
        if text[i] == "(":
            end = text.index(")", i)
            count, times = [int(number) for number in text[i + 1 : end].split("x")]
            data = text[end + 1 : end + 1 + count]
            length += times * (decompressed_length(data, True) if recursive else count)
            i = end + 1 + count
        else:
            length += 1
            i += 1
    return length


text = "".join(file_content.split())  # whitespace is ignored
part_1_res = decompressed_length(text, False)
part_2_res = decompressed_length(text, True)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
