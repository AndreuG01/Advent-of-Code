import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

blocks = file_content.split("\n\n")
seeds = [int(num) for num in blocks[0].split(": ")[1].split(" ")]

# Every map is a list of (destination start, source start, length)
maps = []
for block in blocks[1:]:
    maps.append([tuple(int(num) for num in line.split(" ")) for line in block.splitlines()[1:]])


def seed_location(seed):
    for curr_map in maps:
        for destination, source, length in curr_map:
            if source <= seed < source + length:
                seed += destination - source
                break
    return seed


part_1_res = min(seed_location(seed) for seed in seeds)


def map_ranges(ranges, curr_map):
    # Cut every [start, end) range into the pieces each mapping moves. Whatever
    # no mapping touches stays where it is
    moved = []
    for destination, source, length in curr_map:
        remaining = []
        for start, end in ranges:
            overlap_start = max(start, source)
            overlap_end = min(end, source + length)
            if overlap_start >= overlap_end:
                remaining.append((start, end))
                continue
            moved.append((overlap_start + destination - source, overlap_end + destination - source))
            if start < overlap_start:
                remaining.append((start, overlap_start))
            if overlap_end < end:
                remaining.append((overlap_end, end))
        ranges = remaining
    return moved + ranges


# Part 2: the seeds line is made of (start, length) pairs
ranges = [(seeds[i], seeds[i] + seeds[i + 1]) for i in range(0, len(seeds), 2)]
for curr_map in maps:
    ranges = map_ranges(ranges, curr_map)

part_2_res = min(start for start, _ in ranges)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
