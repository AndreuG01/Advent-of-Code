#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define SIZE_MATRIX 10

static int values[SIZE_MATRIX][SIZE_MATRIX];
static int flashed[SIZE_MATRIX][SIZE_MATRIX];

static int flash(int row, int column, int flashes) {
    if (row >= 0 && row < SIZE_MATRIX && column >= 0 && column < SIZE_MATRIX) {
        values[row][column]++;
        if (flashed[row][column]) {
            values[row][column] = 0;
            return flashes;
        }
        if (values[row][column] > 9) {
            flashed[row][column] = 1;
            flashes++;
            int rows[3] = {row + 1, row - 1, row};
            int columns[3] = {column, column + 1, column - 1};
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (rows[i] != row || columns[j] != column) flashes = flash(rows[i], columns[j], flashes);
                }
            }
            values[row][column] = 0;
        }
    }
    return flashes;
}

static int step(void) {
    memset(flashed, 0, sizeof(flashed));
    int flashes = 0;
    // First, we increase the energy value by 1
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) values[row][column]++;
    }
    // We look for flashed octopus
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) {
            if (values[row][column] > 9) flashes += flash(row, column, 0);
        }
    }
    return flashes;
}

static int any_awake(void) {
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) {
            if (values[row][column] != 0) return 1;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) values[row][column] = file_content[row][column] - '0';
    }

    int part_1_res = 0;
    int part_2_res = 0;

    // All the octopuses are at 0 when they flash at the same time
    while (any_awake()) {
        int flashes = step();
        part_2_res++;
        if (part_2_res <= 100) part_1_res += flashes;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
