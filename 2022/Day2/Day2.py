import sys

file_content = open(sys.argv[1]).read().splitlines()

part_1_res = 0
part_2_res = 0

# PART 1: X, Y, Z are rock, paper, scissors. PART 2: X -> lose, Y -> draw, Z -> win
scores_1 = {"A X": 4, "A Y": 8, "A Z": 3, "B X": 1, "B Y": 5, "B Z": 9, "C X": 7, "C Y": 2, "C Z": 6}
scores_2 = {"A X": 3, "A Y": 4, "A Z": 8, "B X": 1, "B Y": 5, "B Z": 9, "C X": 2, "C Y": 6, "C Z": 7}

for line in file_content:
    part_1_res += scores_1[line]
    part_2_res += scores_2[line]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
