#include <ctype.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

static const char *FONT[][2] = {
    {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"}, {".##.#..##...#...#..#.##.", "C"},
    {"#####...###.#...#...####", "E"}, {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
    {"#..##..######..##..##..#", "H"}, {".###..#...#...#...#..###", "I"}, {"..##...#...#...##..#.##.", "J"},
    {"#..##.#.##..#.#.#.#.#..#", "K"}, {"#...#...#...#...#...####", "L"}, {".##.#..##..##..##..#.##.", "O"},
    {"###.#..##..####.#...#...", "P"}, {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"},
    {"#..##..##..##..##..#.##.", "U"}, {"#...#....#.#..#...#...#.", "Y"}, {"####...#..#..#..#...####", "Z"},
};

// The image is 6 rows of the given width
static void read_letters(char image[6][128], int width, char *letters) {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    int count = 0;
    for (int start = 0; start < width; start += 5) {
        char shape[25];
        for (int row = 0; row < 6; row++) {
            for (int i = 0; i < 4; i++) {
                shape[row * 4 + i] = start + i < width ? image[row][start + i] : '.';
            }
        }
        shape[24] = '\0';
        if (strchr(shape, '#') == NULL) continue;
        char letter = '?';
        for (size_t i = 0; i < sizeof(FONT) / sizeof(FONT[0]); i++) {
            if (strcmp(FONT[i][0], shape) == 0) letter = FONT[i][1][0];
        }
        letters[count++] = letter;
    }
    letters[count] = '\0';
}

static int count_char(const char *layer, int size, char wanted) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (layer[i] == wanted) count++;
    }
    return count;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    char part_2_res[32] = "0";

    // The example image is 2x2, the real one 25x6
    int length = strlen(file_content);
    int width = length >= 150 ? 25 : 2;
    int height = length >= 150 ? 6 : 2;
    int size = width * height;

    int fewest_zeros = INT32_MAX;
    for (int start = 0; start < length; start += size) {
        int zeros = count_char(file_content + start, size, '0');
        if (zeros < fewest_zeros) {
            fewest_zeros = zeros;
            part_1_res = count_char(file_content + start, size, '1') * count_char(file_content + start, size, '2');
        }
    }

    // The first layer that isn't transparent (2) gives the colour of each pixel
    char image[6][128];
    for (int i = 0; i < size; i++) {
        int start = 0;
        while (file_content[start + i] == '2') start += size;
        image[i / width][i % width] = file_content[start + i] == '1' ? '#' : '.';
    }
    if (height == 6) read_letters(image, width, part_2_res);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
