import sys

file_content = open(sys.argv[1]).read().split()

numbers = [int(num) for num in file_content]


def grove_coordinates(key: int, rounds: int) -> int:
    n = len(numbers)
    # Numbers repeat, so what moves around are their original positions
    order = list(range(n))

    for _ in range(rounds):
        for i in range(n):
            position = order.index(i)
            order.pop(position)
            order.insert((position + numbers[i] * key) % (n - 1), i)

    zero_position = order.index(numbers.index(0))
    return sum([numbers[order[(zero_position + offset) % n]] * key for offset in [1000, 2000, 3000]])


part_1_res = grove_coordinates(1, 1)
part_2_res = grove_coordinates(811589153, 10)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
