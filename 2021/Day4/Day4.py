import sys

file_content = open(sys.argv[1]).read().splitlines()


def read_bingos() -> list:
    # Each element is [number, visited]
    numbers = " ".join(file_content[1:]).split()
    numbers = [[int(number), False] for number in numbers]
    return [[numbers[i + row * 5:i + row * 5 + 5] for row in range(5)] for i in range(0, len(numbers), 25)]


def bingo_wins(bingo: list) -> bool:
    for i in range(5):
        if all([bingo[i][j][1] for j in range(5)]): return True
        if all([bingo[j][i][1] for j in range(5)]): return True
    return False


def get_winning_bingo(bingos: list):
    for bingo in bingos:
        if bingo_wins(bingo): return bingo
    return None


def mark_number_visited(bingos: list, number: int):
    for bingo in bingos:
        for row in bingo:
            for element in row:
                if element[0] == number: element[1] = True


def get_score_bingo(bingo: list, last_num_called: int) -> int:
    return sum([element[0] for row in bingo for element in row if not element[1]]) * last_num_called


int_numbers = [int(number) for number in file_content[0].split(",")]

# Part 1: the first bingo to win
all_bingos = read_bingos()
for number in int_numbers:
    mark_number_visited(all_bingos, number)
    winning_bingo = get_winning_bingo(all_bingos)
    if winning_bingo is not None:
        part_1_res = get_score_bingo(winning_bingo, number)
        break

# Part 2: the last bingo to win
all_bingos = read_bingos()
for number in int_numbers:
    mark_number_visited(all_bingos, number)
    winning_bingo = get_winning_bingo(all_bingos)
    # More than one bingo can win at the same time, so all the winning ones have to go
    while winning_bingo is not None and len(all_bingos) != 1:
        all_bingos.remove(winning_bingo)
        winning_bingo = get_winning_bingo(all_bingos)
    if winning_bingo is not None and len(all_bingos) == 1:
        part_2_res = get_score_bingo(winning_bingo, number)
        break


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
