#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CYCLES 6
#define DEPTH (2 * CYCLES + 3)  // z and w only grow one step each cycle, from 0

// The whole file, without the whitespace at the end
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
    fclose(file);
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// C has no sets, but the cubes can only spread CYCLES steps from the start,
// so a plain array holds all the space they can reach
static int boot(char **lines, int rows, int dimensions) {
    int width = strlen(lines[0]);
    int side = (rows > width ? rows : width) + 2 * CYCLES + 2;
    int w_depth = dimensions == 4 ? DEPTH : 1;
    int cells = side * side * DEPTH * w_depth;

    bool *active = calloc(cells, sizeof(bool));
    int *counts = malloc(cells * sizeof(int));

    #define INDEX(x, y, z, w) ((((w) * DEPTH + (z)) * side + (y)) * side + (x))

    int centre = DEPTH / 2;
    int w_centre = w_depth / 2;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < width; x++) {
            if (lines[y][x] == '#') active[INDEX(x + CYCLES + 1, y + CYCLES + 1, centre, w_centre)] = true;
        }
    }

    int w_reach = dimensions == 4 ? 1 : 0;
    for (int cycle = 0; cycle < CYCLES; cycle++) {
        // Every active cube adds 1 to all its neighbours
        memset(counts, 0, cells * sizeof(int));
        for (int w = 0; w < w_depth; w++) {
            for (int z = 0; z < DEPTH; z++) {
                for (int y = 0; y < side; y++) {
                    for (int x = 0; x < side; x++) {
                        if (!active[INDEX(x, y, z, w)]) continue;
                        for (int d_w = -w_reach; d_w <= w_reach; d_w++) {
                            for (int d_z = -1; d_z <= 1; d_z++) {
                                for (int d_y = -1; d_y <= 1; d_y++) {
                                    for (int d_x = -1; d_x <= 1; d_x++) {
                                        if (d_x == 0 && d_y == 0 && d_z == 0 && d_w == 0) continue;
                                        counts[INDEX(x + d_x, y + d_y, z + d_z, w + d_w)]++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        for (int cell = 0; cell < cells; cell++) {
            active[cell] = counts[cell] == 3 || (counts[cell] == 2 && active[cell]);
        }
    }

    int res = 0;
    for (int cell = 0; cell < cells; cell++) {
        if (active[cell]) res++;
    }
    free(active);
    free(counts);
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int rows;
    char **lines = split_lines(file_content, &rows);

    int part_1_res = boot(lines, rows, 3);
    int part_2_res = boot(lines, rows, 4);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
