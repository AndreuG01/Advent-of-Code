import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

lines = file_content.splitlines()
copies = [1] * len(lines)  # copies[i] = how many instances of card i we have

for i, line in enumerate(lines):
    split_1 = line.split(":")
    
    nums = split_1[1].split("|")
    win_nums = nums[0].split(" ")
    my_nums = nums[1].split(" ")
    
    win_nums = [num for num in win_nums if num != ""]
    my_nums = [num for num in my_nums if num != ""]
    
    points = len([num for num in my_nums if num in win_nums])
    if points > 0:
        part_1_res += 2 ** (points - 1)

    # Every instance of this card wins one copy of each of the next cards
    for j in range(i + 1, min(i + 1 + points, len(lines))):
        copies[j] += copies[i]

part_2_res = sum(copies)

print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
