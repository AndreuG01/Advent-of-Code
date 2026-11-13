#include <ctype.h>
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

#define MINUTES 1000000000

static int height, width;

// An area is one block of height * width acres
static char *next_minute(const char *area) {
    char *new_area = malloc((size_t)height * width);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int trees = 0;
            int yards = 0;
            for (int j = y - 1; j <= y + 1; j++) {
                for (int i = x - 1; i <= x + 1; i++) {
                    if (j < 0 || j >= height || i < 0 || i >= width || (i == x && j == y)) continue;
                    trees += area[j * width + i] == '|';
                    yards += area[j * width + i] == '#';
                }
            }
            char acre = area[y * width + x];
            if (acre == '.' && trees >= 3) acre = '|';
            else if (acre == '|' && yards >= 3) acre = '#';
            else if (acre == '#' && !(yards >= 1 && trees >= 1)) acre = '.';
            new_area[y * width + x] = acre;
        }
    }
    return new_area;
}

static int resource_value(const char *area) {
    int trees = 0;
    int yards = 0;
    for (int i = 0; i < height * width; i++) {
        trees += area[i] == '|';
        yards += area[i] == '#';
    }
    return trees * yards;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char **lines = split_lines(file_content, &height);
    width = strlen(lines[0]);
    char *area = malloc((size_t)height * width);
    for (int y = 0; y < height; y++) memcpy(area + (size_t)y * width, lines[y], width);

    // The area ends up repeating, so the far future is somewhere in the loop.
    // There are few minutes before it does, so the history is searched directly
    int capacity = 1024;
    char **history = malloc(capacity * sizeof(char *));
    int minute = 0;
    int loop_start = -1;
    while (loop_start < 0) {
        for (int i = 0; i < minute; i++) {
            if (memcmp(history[i], area, (size_t)height * width) == 0) loop_start = i;
        }
        if (loop_start >= 0) break;

        if (minute == capacity) {
            capacity *= 2;
            history = realloc(history, capacity * sizeof(char *));
        }
        history[minute] = area;
        area = next_minute(area);
        minute++;
    }

    int loop_length = minute - loop_start;

    int part_1_res = resource_value(history[10]);
    int part_2_res = resource_value(history[loop_start + (MINUTES - loop_start) % loop_length]);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
