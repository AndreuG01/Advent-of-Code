#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

// Each letter is 6 wide and 10 tall, one row after the other
static const char *FONT[][2] = {
    {"..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#", "A"},
    {"#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.", "B"},
    {".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.", "C"},
    {"###### #..... #..... #..... #####. #..... #..... #..... #..... ######", "E"},
    {"###### #..... #..... #..... #####. #..... #..... #..... #..... #.....", "F"},
    {".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#", "G"},
    {"#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#", "H"},
    {"...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..", "J"},
    {"#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#", "K"},
    {"#..... #..... #..... #..... #..... #..... #..... #..... #..... ######", "L"},
    {"#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#", "N"},
    {"#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....", "P"},
    {"#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#", "R"},
    {"#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#", "X"},
    {"###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######", "Z"},
};

typedef struct {
    int x, y, vx, vy;
} Point;

static Point *points;
static int num_points;

static int height_at(int second) {
    int min_y = INT_MAX;
    int max_y = INT_MIN;
    for (int i = 0; i < num_points; i++) {
        int y = points[i].y + points[i].vy * second;
        if (y < min_y) min_y = y;
        if (y > max_y) max_y = y;
    }
    return max_y - min_y;
}

static char read_letter(const char *rows) {
    for (size_t i = 0; i < sizeof(FONT) / sizeof(FONT[0]); i++) {
        if (strcmp(FONT[i][0], rows) == 0) return FONT[i][1][0];
    }
    return '?';
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_2_res = 0;

    // e.g. "position=< 9,  1> velocity=< 0,  2>"
    char **lines = split_lines(file_content, &num_points);
    points = malloc(num_points * sizeof(Point));
    for (int i = 0; i < num_points; i++) {
        Point *p = &points[i];
        sscanf(lines[i], "position=< %d, %d> velocity=< %d, %d>", &p->x, &p->y, &p->vx, &p->vy);
    }

    // The points come together and then spread again: the message is at the smallest height
    int second = 0;
    while (height_at(second + 1) < height_at(second)) second++;
    part_2_res = second;

    int min_x = INT_MAX, max_x = INT_MIN, min_y = INT_MAX, max_y = INT_MIN;
    for (int i = 0; i < num_points; i++) {
        points[i].x += points[i].vx * second;
        points[i].y += points[i].vy * second;
        if (points[i].x < min_x) min_x = points[i].x;
        if (points[i].x > max_x) max_x = points[i].x;
        if (points[i].y < min_y) min_y = points[i].y;
        if (points[i].y > max_y) max_y = points[i].y;
    }

    int width = max_x - min_x + 1;
    int height = max_y - min_y + 1;
    bool *stars = calloc((size_t)width * height, sizeof(bool));
    for (int i = 0; i < num_points; i++) {
        stars[(points[i].y - min_y) * width + points[i].x - min_x] = true;
    }

    // Letters are 6 wide with 2 columns between them
    char *part_1_res = calloc(width / 8 + 2, sizeof(char));
    char *rows = malloc(height * 7 + 1);
    int num_letters = 0;
    for (int left = 0; left < width; left += 8) {
        int length = 0;
        for (int y = 0; y < height; y++) {
            for (int x = left; x < left + 6; x++) {
                rows[length++] = x < width && stars[y * width + x] ? '#' : '.';
            }
            rows[length++] = ' ';
        }
        rows[length - 1] = '\0';
        part_1_res[num_letters++] = read_letter(rows);
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
