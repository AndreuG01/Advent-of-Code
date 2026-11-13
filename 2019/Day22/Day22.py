import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0


def shuffle(size: int) -> tuple:
    # A shuffle moves the card at position p to (a * p + b) % size
    a, b = 1, 0
    for line in file_content.splitlines():
        if line == "deal into new stack":
            a, b = -a, -b - 1
        elif line.startswith("cut"):
            b -= int(line.split(" ")[-1])
        else:
            increment = int(line.split(" ")[-1])
            a, b = a * increment, b * increment
    return a % size, b % size


def repeat(a: int, b: int, times: int, size: int) -> tuple:
    # Same as modular exponentiation: applying the shuffle to itself doubles it
    result_a, result_b = 1, 0
    while times > 0:
        if times % 2 == 1:
            result_a, result_b = result_a * a % size, (result_b * a + b) % size
        a, b = a * a % size, (a * b + b) % size
        times //= 2
    return result_a, result_b


size = 10007
a, b = shuffle(size)
part_1_res = (a * 2019 + b) % size

# Which card ends at position 2020: undo a * p + b
size = 119315717514047
a, b = repeat(*shuffle(size), 101741582076661, size)
part_2_res = (2020 - b) * pow(a, -1, size) % size


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
