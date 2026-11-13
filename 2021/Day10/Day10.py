import sys

file_content = open(sys.argv[1]).read().splitlines()

closing_characters = {"[": "]", "(": ")", "<": ">", "{": "}"}
corrupted_score = {")": 3, "]": 57, "}": 1197, ">": 25137}
closing_score = {")": 1, "]": 2, "}": 3, ">": 4}

part_1_res = 0
score_list = []

for line in file_content:
    stack = []
    corrupted = False
    for char in line:
        if char in closing_characters:
            # If the character is not a closing character, push it to the stack
            stack.append(char)
        elif closing_characters[stack.pop()] != char:
            # The top character does not close the chunk
            part_1_res += corrupted_score[char]
            corrupted = True
            break

    if not corrupted:
        total_score = 0
        for char in reversed(stack):
            total_score = total_score * 5 + closing_score[closing_characters[char]]
        score_list.append(total_score)

part_2_res = sorted(score_list)[len(score_list) // 2]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
