import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def dragon(data, length) -> str:
    flip = str.maketrans("01", "10")
    while len(data) < length:
        data = data + "0" + data[::-1].translate(flip)
    return data[:length]


def checksum(data) -> str:
    # Each round halves the length until it's odd, so a checksum character comes
    # from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    chunk = 1
    while (len(data) // chunk) % 2 == 0:
        chunk *= 2

    res = ""
    for start in range(0, len(data), chunk):
        res += "1" if data.count("1", start, start + chunk) % 2 == 0 else "0"
    return res


# The example fills a smaller disk
part_1_res = checksum(dragon(file_content, 20 if "example" in sys.argv[1] else 272))
part_2_res = checksum(dragon(file_content, 35651584))


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
