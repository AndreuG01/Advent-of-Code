import sys

file_content = open(sys.argv[1]).read().splitlines()


def parse_number(line: str) -> list:
    # A number is stored as its regular numbers in order, each as [value, depth]
    number = []
    depth = 0
    for char in line:
        if char == "[": depth += 1
        elif char == "]": depth -= 1
        elif char != ",": number.append([int(char), depth])
    return number


def explode(number: list) -> bool:
    for i in range(len(number) - 1):
        if number[i][1] > 4:
            left = number[i][0]
            right = number[i + 1][0]
            if i > 0: number[i - 1][0] += left
            if i + 2 < len(number): number[i + 2][0] += right
            number[i:i + 2] = [[0, 4]]
            return True
    return False


def split(number: list) -> bool:
    for i in range(len(number)):
        value, depth = number[i]
        if value >= 10:
            number[i:i + 1] = [[value // 2, depth + 1], [value - value // 2, depth + 1]]
            return True
    return False


def add(first: list, second: list) -> list:
    number = [[value, depth + 1] for value, depth in first + second]
    # Explodes always go first, splits only when there is nothing to explode
    while explode(number) or split(number):
        pass
    return number


def magnitude(original: list) -> int:
    number = [list(element) for element in original]
    while len(number) > 1:
        # The deepest numbers always come in pairs
        deepest = max([depth for _, depth in number])
        for i in range(len(number) - 1):
            if number[i][1] == deepest and number[i + 1][1] == deepest:
                number[i:i + 2] = [[3 * number[i][0] + 2 * number[i + 1][0], deepest - 1]]
                break
    return number[0][0]


numbers = [parse_number(line) for line in file_content]

total = numbers[0]
for number in numbers[1:]:
    total = add(total, number)

part_1_res = magnitude(total)
part_2_res = max([magnitude(add(first, second)) for first in numbers for second in numbers if first is not second])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
