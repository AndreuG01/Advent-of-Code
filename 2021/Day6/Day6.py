import sys

file_content = open(sys.argv[1]).read().splitlines()

numbers = [int(number) for number in file_content[0].split(",")]

# Fish with the same timer behave the same, so only count how many there are
fish_per_timer = [numbers.count(timer) for timer in range(9)]

for day in range(256):
    new_fish = fish_per_timer.pop(0)
    fish_per_timer[6] += new_fish
    fish_per_timer.append(new_fish)
    if day == 79:
        part_1_res = sum(fish_per_timer)

part_2_res = sum(fish_per_timer)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
