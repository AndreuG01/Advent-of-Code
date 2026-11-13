import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

labels = [int(char) for char in file_content]


def play(cups: list, moves: int) -> list:
    # next_cup[c] = the cup clockwise of c, so moving cups is only changing three links
    next_cup = [0] * (len(cups) + 1)
    for i, cup in enumerate(cups):
        next_cup[cup] = cups[(i + 1) % len(cups)]

    current = cups[0]
    for _ in range(moves):
        first = next_cup[current]
        second = next_cup[first]
        third = next_cup[second]

        destination = current - 1 or len(cups)
        while destination in (first, second, third):
            destination = destination - 1 or len(cups)

        next_cup[current] = next_cup[third]
        next_cup[third] = next_cup[destination]
        next_cup[destination] = first
        current = next_cup[current]
    return next_cup


next_cup = play(labels, 100)
cup = next_cup[1]
part_1_res = ""
while cup != 1:
    part_1_res += str(cup)
    cup = next_cup[cup]

# Part 2: the same game with many more cups
cups = labels + list(range(max(labels) + 1, 1000001))
next_cup = play(cups, 10000000)
part_2_res = next_cup[1] * next_cup[next_cup[1]]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
