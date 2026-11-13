import sys

file_content = open(sys.argv[1]).read().splitlines()

BLOCK_LENGTH = 18
NUM_DIGITS = 14


def find_model_number(largest: bool) -> str:
    # The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
    # Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
    # every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
    digits = [0] * NUM_DIGITS
    stack = []
    for i in range(NUM_DIGITS):
        divide = int(file_content[i * BLOCK_LENGTH + 4].split(" ")[2])
        b = int(file_content[i * BLOCK_LENGTH + 5].split(" ")[2])
        c = int(file_content[i * BLOCK_LENGTH + 15].split(" ")[2])
        if divide == 1:
            stack.append((i, c))
        else:
            previous, previous_c = stack.pop()
            difference = previous_c + b  # digits[i] = digits[previous] + difference
            digits[previous] = min(9, 9 - difference) if largest else max(1, 1 - difference)
            digits[i] = digits[previous] + difference
    return "".join([str(digit) for digit in digits])


part_1_res = find_model_number(True)
part_2_res = find_model_number(False)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
