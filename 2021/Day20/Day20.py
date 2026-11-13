import sys

file_content = open(sys.argv[1]).read().splitlines()

# The algorithm can be split over several lines, up to the first empty line
separator = file_content.index("")
algorithm = "".join(file_content[:separator])
image = [[char == "#" for char in line] for line in file_content[separator + 1:]]

# The infinite outside is all the same pixel, but it can change on every step
outside = False

for step in range(50):
    rows = len(image)
    columns = len(image[0])
    enhanced = [[False] * (columns + 2) for _ in range(rows + 2)]
    for i in range(rows + 2):
        for j in range(columns + 2):
            index = 0
            for row in range(i - 2, i + 1):
                for column in range(j - 2, j + 1):
                    inside = 0 <= row < rows and 0 <= column < columns
                    pixel = image[row][column] if inside else outside
                    index = index * 2 + pixel
            enhanced[i][j] = algorithm[index] == "#"
    outside = algorithm[511 if outside else 0] == "#"
    image = enhanced
    if step == 1:
        part_1_res = sum([sum(row) for row in image])

part_2_res = sum([sum(row) for row in image])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
