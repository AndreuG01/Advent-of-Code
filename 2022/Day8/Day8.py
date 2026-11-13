import sys

file_content = open(sys.argv[1]).read().split()

trees = [[int(char) for char in line] for line in file_content]
rows = len(trees)
columns = len(trees[0])


def look(curr_tree, line_of_trees):
    # Returns how many trees are seen and if the view reaches the edge
    score = 0
    for tree in line_of_trees:
        score += 1
        if tree >= curr_tree:
            return score, False
    return score, True


part_1_res = 0
part_2_res = 0

for i in range(rows):
    for j in range(columns):
        curr_tree = trees[i][j]
        left = look(curr_tree, trees[i][:j][::-1])
        right = look(curr_tree, trees[i][j + 1:])
        top = look(curr_tree, [trees[row][j] for row in range(i - 1, -1, -1)])
        bottom = look(curr_tree, [trees[row][j] for row in range(i + 1, rows)])

        part_2_res = max(part_2_res, left[0] * right[0] * top[0] * bottom[0])
        if left[1] or right[1] or top[1] or bottom[1]:
            part_1_res += 1


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
