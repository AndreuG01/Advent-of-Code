import sys
import re
from hashlib import md5

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def find_64th_key(stretch) -> int:
    hashes = []  # each hash is needed by the next 1000 indices, so keep them

    def hash_at(index) -> str:
        while len(hashes) <= index:
            digest = md5(f"{file_content}{len(hashes)}".encode()).hexdigest()
            for _ in range(stretch):
                digest = md5(digest.encode()).hexdigest()
            hashes.append(digest)
        return hashes[index]

    keys = 0
    index = 0
    while True:
        triplet = re.search(r"(.)\1\1", hash_at(index))  # only the first triplet counts
        if triplet:
            five = triplet.group(1) * 5
            if any(five in hash_at(other) for other in range(index + 1, index + 1001)):
                keys += 1
                if keys == 64:
                    return index
        index += 1


part_1_res = find_64th_key(0)
part_2_res = find_64th_key(2016)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
