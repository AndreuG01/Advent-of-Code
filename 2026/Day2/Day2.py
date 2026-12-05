import sys

file_content = open(sys.argv[1]).read().strip()


sorting_weights = ["r", "v", "b", "g", "y", "o"]
file_content_sorted = "".join(sorted(file_content, key=sorting_weights.index))


sequence = "roygbv"

# robot at r and have to go to v --> 0, 5 -> distance 5
# robot at y and have to go to r --> 2, 0 -> distance 4 | len(sequence) - (2 - 0)
# robot at g and have to go to y --> 3, 2 -> distance 5 | 6 - (3-2)


def solve(file_content):

    curr_char = "r"
    distance = 0

    for char in file_content:
        index_char = sequence.index(char)
        index_curr = sequence.index(curr_char)
        if index_char == index_curr: dist_delta = len(sequence)
        elif index_char > index_curr: # Go to the right
            dist_delta = index_char - index_curr
        else: 
            dist_delta = len(sequence) - (index_curr - index_char )
        
        distance += dist_delta
        curr_char = char
    
    return distance
        

part_1_res = solve(file_content)
part_2_res = solve(file_content_sorted)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
