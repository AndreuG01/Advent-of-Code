#include <ctype.h>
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
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

// The screen shows letters 5 columns wide, the last one usually empty
static const char *font[][2] = {
    {".##..#..#.#..#.####.#..#.#..#.", "A"},
    {"###..#..#.###..#..#.#..#.###..", "B"},
    {".##..#..#.#....#....#..#..##..", "C"},
    {"####.#....###..#....#....####.", "E"},
    {"####.#....###..#....#....#....", "F"},
    {".##..#..#.#....#.##.#..#..###.", "G"},
    {"#..#.#..#.####.#..#.#..#.#..#.", "H"},
    {".###...#....#....#....#...###.", "I"},
    {"..##....#....#....#.#..#..##..", "J"},
    {"#..#.#.#..##...#.#..#.#..#..#.", "K"},
    {"#....#....#....#....#....####.", "L"},
    {".##..#..#.#..#.#..#.#..#..##..", "O"},
    {"###..#..#.#..#.###..#....#....", "P"},
    {"###..#..#.#..#.###..#.#..#..#.", "R"},
    {".###.#....#.....##.....#.###..", "S"},
    {"#..#.#..#.#..#.#..#.#..#..##..", "U"},
    {"#...##...#.#.#...#....#....#..", "Y"},
    {"####....#...#...#...#....####.", "Z"},
};

#define MAX_WIDTH 50
#define MAX_HEIGHT 6

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int part_1_res = 0;
    char part_2_res[MAX_WIDTH / 5 + 1] = "";

    // The example uses a smaller screen
    bool is_example = strstr(argv[1], "example") != NULL;
    int width = is_example ? 7 : MAX_WIDTH;
    int height = is_example ? 3 : MAX_HEIGHT;
    bool screen[MAX_HEIGHT][MAX_WIDTH] = {{false}};

    for (int i = 0; i < num_lines; i++) {
        int a, b;
        if (sscanf(lines[i], "rect %dx%d", &a, &b) == 2) {
            for (int row = 0; row < b; row++) {
                for (int col = 0; col < a; col++) screen[row][col] = true;
            }
        } else if (sscanf(lines[i], "rotate row y=%d by %d", &a, &b) == 2) {
            bool old[MAX_WIDTH];
            memcpy(old, screen[a], sizeof(old));
            for (int col = 0; col < width; col++) screen[a][col] = old[(col - b % width + width) % width];
        } else if (sscanf(lines[i], "rotate column x=%d by %d", &a, &b) == 2) {
            bool column[MAX_HEIGHT];
            for (int row = 0; row < height; row++) column[row] = screen[row][a];
            for (int row = 0; row < height; row++) screen[row][a] = column[(row - b % height + height) % height];
        }
    }

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) part_1_res += screen[row][col];
    }

    int num_letters = 0;
    for (int start = 0; start < width - 4; start += 5) {
        char shape[MAX_HEIGHT * 5 + 1];
        int length = 0;
        for (int row = 0; row < height; row++) {
            for (int col = start; col < start + 5; col++) shape[length++] = screen[row][col] ? '#' : '.';
        }
        shape[length] = '\0';

        char letter = '?';
        for (size_t i = 0; i < sizeof(font) / sizeof(font[0]); i++) {
            if (strcmp(font[i][0], shape) == 0) letter = font[i][1][0];
        }
        part_2_res[num_letters++] = letter;
    }
    part_2_res[num_letters] = '\0';

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
