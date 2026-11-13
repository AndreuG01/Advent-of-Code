#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

// Sand spreads from x = 500 as far as the floor is deep, so this holds any input of this size
#define WIDTH 2048
#define HEIGHT 1024

static bool rocks[WIDTH][HEIGHT];
static bool blocked[WIDTH][HEIGHT];
static int max_y;

// Drops one unit of sand from 500,0. Sets where it stops.
static void drop_sand(int *sand_x, int *sand_y) {
    int x = 500, y = 0;
    while (y < max_y) {
        if (!blocked[x][y + 1]) {
            y++;
        } else if (!blocked[x - 1][y + 1]) {
            x--;
            y++;
        } else if (!blocked[x + 1][y + 1]) {
            x++;
            y++;
        } else {
            break;
        }
    }
    *sand_x = x;
    *sand_y = y;
}

static int min(int a, int b) {
    return a < b ? a : b;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    int lowest = 0;
    for (int i = 0; i < count; i++) {
        char *c = lines[i];
        int x1 = -1, y1 = -1;
        while (*c) {
            int x2 = strtol(c, &c, 10);
            int y2 = strtol(c + 1, &c, 10);
            if (x1 >= 0) {
                for (int x = min(x1, x2); x <= max(x1, x2); x++) {
                    for (int y = min(y1, y2); y <= max(y1, y2); y++) {
                        rocks[x][y] = true;
                        lowest = max(lowest, y);
                    }
                }
            }
            x1 = x2;
            y1 = y2;
            if (*c) c += 4;  // skip " -> "
        }
    }

    // The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
    max_y = lowest + 1;

    // Part 1 ends with the first sand passing every rock
    memcpy(blocked, rocks, sizeof(rocks));
    int part_1_res = 0;
    int x, y;
    while (true) {
        drop_sand(&x, &y);
        if (y >= max_y) break;
        blocked[x][y] = true;
        part_1_res++;
    }

    memcpy(blocked, rocks, sizeof(rocks));
    int part_2_res = 0;
    while (true) {
        drop_sand(&x, &y);
        blocked[x][y] = true;
        part_2_res++;
        if (x == 500 && y == 0) break;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
