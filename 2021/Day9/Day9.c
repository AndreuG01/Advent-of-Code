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

static char **all_points;
static int num_rows, num_columns;
static char *visited;

static int compare_ints(const void *first, const void *second) {
    return *(const int *)first - *(const int *)second;
}

static int inside(int row, int column) {
    return row >= 0 && row < num_rows && column >= 0 && column < num_columns;
}

static const int STEPS[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

static int size_bassin(int row, int column) {
    if (all_points[row][column] == '9' || visited[row * num_columns + column]) return 0;
    visited[row * num_columns + column] = 1;
    int size = 1;
    for (int i = 0; i < 4; i++) {
        int next_row = row + STEPS[i][0];
        int next_column = column + STEPS[i][1];
        if (inside(next_row, next_column)) size += size_bassin(next_row, next_column);
    }
    return size;
}

int main(int argc, char **argv) {
    all_points = read_lines(argv[1], &num_rows);
    num_columns = strlen(all_points[0]);
    visited = calloc((size_t)num_rows * num_columns, 1);

    int part_1_res = 0;
    int *bassin_sizes = malloc((size_t)num_rows * num_columns * sizeof(int));
    int amount = 0;

    for (int row = 0; row < num_rows; row++) {
        for (int column = 0; column < num_columns; column++) {
            int lowest = 1;
            for (int i = 0; i < 4; i++) {
                int next_row = row + STEPS[i][0];
                int next_column = column + STEPS[i][1];
                if (inside(next_row, next_column) && all_points[row][column] >= all_points[next_row][next_column]) lowest = 0;
            }
            if (lowest) {
                part_1_res += all_points[row][column] - '0' + 1;
                bassin_sizes[amount++] = size_bassin(row, column);
            }
        }
    }

    qsort(bassin_sizes, amount, sizeof(int), compare_ints);
    int part_2_res = bassin_sizes[amount - 1] * bassin_sizes[amount - 2] * bassin_sizes[amount - 3];

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
