import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

for line in file_content.splitlines():
    # e.g. "1-3 a: abcde"
    policy, letter, password = line.split(" ")
    low, high = [int(val) for val in policy.split("-")]
    letter = letter[0]

    if low <= password.count(letter) <= high:
        part_1_res += 1
    # The positions start at 1, and exactly one of them can have the letter
    if (password[low - 1] == letter) != (password[high - 1] == letter):
        part_2_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
