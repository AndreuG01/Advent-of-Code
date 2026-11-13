import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def evaluate(tokens: list, pos: int, addition_first: bool) -> tuple[int, int]:
    # Evaluates from pos to the closing parenthesis.
    # Returns the value and the position after it.
    # With addition_first, the sums are kept in value and multiplied at the end
    product = 1
    value, pos = operand(tokens, pos, addition_first)
    while pos < len(tokens) and tokens[pos] != ")":
        right, next_pos = operand(tokens, pos + 1, addition_first)
        if tokens[pos] == "+":
            value += right
        elif addition_first:
            product *= value
            value = right
        else:
            value *= right
        pos = next_pos
    return product * value, pos


def operand(tokens: list, pos: int, addition_first: bool) -> tuple[int, int]:
    if tokens[pos] == "(":
        value, pos = evaluate(tokens, pos + 1, addition_first)
        return value, pos + 1  # skip the ")"
    return int(tokens[pos]), pos + 1


for line in file_content.splitlines():
    tokens = line.replace("(", "( ").replace(")", " )").split(" ")
    part_1_res += evaluate(tokens, 0, False)[0]
    part_2_res += evaluate(tokens, 0, True)[0]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
