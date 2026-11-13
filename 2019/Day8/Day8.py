import sys

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

FONT = {
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
    "###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
}


def read_letters(image: list[str]) -> str:
    # Letters are 4 wide and 6 tall, with 1 empty column between them
    letters = ""
    for start in range(0, len(image[0]), 5):
        shape = "".join(row[start:start + 4].ljust(4, ".") for row in image)
        if "#" in shape:
            letters += FONT.get(shape, "?")
    return letters


# The example image is 2x2, the real one 25x6
width, height = (25, 6) if len(file_content) >= 150 else (2, 2)
size = width * height
layers = [file_content[i:i + size] for i in range(0, len(file_content), size)]

fewest_zeros = min(layers, key=lambda layer: layer.count("0"))
part_1_res = fewest_zeros.count("1") * fewest_zeros.count("2")

# The first layer that isn't transparent (2) gives the colour of each pixel
pixels = ""
for i in range(size):
    colour = next(layer[i] for layer in layers if layer[i] != "2")
    pixels += "#" if colour == "1" else "."
image = [pixels[i:i + width] for i in range(0, size, width)]
if height == 6:
    part_2_res = read_letters(image)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
