import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = ""
part_2_res = ""

# The example scrambles a shorter password
is_example = "example" in sys.argv[1]
password = "abcde" if is_example else "abcdefgh"
scrambled = "decab" if is_example else "fbgdceah"

operations = [line.split(" ") for line in file_content.splitlines()]


def rotate_left(chars, steps):
    steps %= len(chars)
    return chars[steps:] + chars[:steps]


def rotate_on_letter(chars, letter):
    index = chars.index(letter)
    steps = 1 + index + (1 if index >= 4 else 0)
    return rotate_left(chars, -steps)


def apply(chars, words):
    chars = list(chars)
    if words[0] == "swap" and words[1] == "position":
        x, y = int(words[2]), int(words[5])
        chars[x], chars[y] = chars[y], chars[x]
    elif words[0] == "swap":
        x, y = chars.index(words[2]), chars.index(words[5])
        chars[x], chars[y] = chars[y], chars[x]
    elif words[0] == "rotate" and words[1] == "based":
        chars = rotate_on_letter(chars, words[6])
    elif words[0] == "rotate":
        steps = int(words[2])
        chars = rotate_left(chars, steps if words[1] == "left" else -steps)
    elif words[0] == "reverse":
        x, y = int(words[2]), int(words[4])
        chars[x : y + 1] = chars[x : y + 1][::-1]
    else:  # move
        x, y = int(words[2]), int(words[5])
        chars.insert(y, chars.pop(x))
    return chars


def undo(chars, words):
    chars = list(chars)
    if words[0] == "rotate" and words[1] == "based":
        # No direct inverse: look for the rotation that would have given this
        for steps in range(len(chars)):
            candidate = rotate_left(chars, steps)
            if rotate_on_letter(candidate, words[6]) == chars:
                return candidate
    elif words[0] == "rotate":
        steps = int(words[2])
        return rotate_left(chars, -steps if words[1] == "left" else steps)
    elif words[0] == "move":
        x, y = int(words[2]), int(words[5])
        chars.insert(x, chars.pop(y))
        return chars
    return apply(chars, words)  # swaps and reversals undo themselves


chars = list(password)
for words in operations:
    chars = apply(chars, words)
part_1_res = "".join(chars)

chars = list(scrambled)
for words in reversed(operations):
    chars = undo(chars, words)
part_2_res = "".join(chars)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
