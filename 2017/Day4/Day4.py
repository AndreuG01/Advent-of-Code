import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

for line in file_content.splitlines():
    words = line.split()
    if len(set(words)) == len(words):
        part_1_res += 1

    # Anagrams have the same letters once sorted
    sorted_words = ["".join(sorted(word)) for word in words]
    if len(set(sorted_words)) == len(sorted_words):
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
