import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

area = file_content.splitlines()
height = len(area)
width = len(area[0])


def next_minute(area: list) -> list:
    new_area = []
    for y in range(height):
        row = []
        for x in range(width):
            around = [
                area[j][i]
                for j in range(max(y - 1, 0), min(y + 2, height))
                for i in range(max(x - 1, 0), min(x + 2, width))
                if (i, j) != (x, y)
            ]
            acre = area[y][x]
            if acre == "." and around.count("|") >= 3:
                acre = "|"
            elif acre == "|" and around.count("#") >= 3:
                acre = "#"
            elif acre == "#" and not (around.count("#") >= 1 and around.count("|") >= 1):
                acre = "."
            row.append(acre)
        new_area.append("".join(row))
    return new_area


def resource_value(area: list) -> int:
    text = "".join(area)
    return text.count("|") * text.count("#")


MINUTES = 1000000000

# The area ends up repeating, so the far future is somewhere in the loop
seen = {}
history = []
minute = 0
while tuple(area) not in seen:
    seen[tuple(area)] = minute
    history.append(area)
    area = next_minute(area)
    minute += 1

loop_start = seen[tuple(area)]
loop_length = minute - loop_start

part_1_res = resource_value(history[10])
part_2_res = resource_value(history[loop_start + (MINUTES - loop_start) % loop_length])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
