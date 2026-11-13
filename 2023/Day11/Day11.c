#include <ctype.h>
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

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

typedef struct {
    int row, col;
} Pos;

static int count_between(const int *values, int length, int a, int b) {
    int low = a < b ? a : b;
    int high = a < b ? b : a;
    int res = 0;
    for (int i = 0; i < length; i++) res += low <= values[i] && values[i] <= high;
    return res;
}

static long long solve(const Pos *positions, int num_positions, long long increase,
                       const int *double_rows, int num_rows, const int *double_cols, int num_cols) {
    long long res = 0;
    for (int i = 0; i < num_positions; i++) {
        for (int j = i + 1; j < num_positions; j++) {
            Pos a = positions[i];
            Pos b = positions[j];
            int length = count_between(double_rows, num_rows, a.row, b.row)
                       + count_between(double_cols, num_cols, a.col, b.col);

            // Manhattan distance between the pair of galaxies
            res += abs(a.row - b.row) + abs(a.col - b.col) + length * increase;
        }
    }
    return res;
}

int main(int argc, char **argv) {
    int total_rows;
    char **file_content = split_lines(read_file(argv[1]), &total_rows);
    int total_cols = strlen(file_content[0]);

    // First, expand the input
    int *double_rows = malloc(total_rows * sizeof(int));
    int *double_cols = malloc(total_cols * sizeof(int));
    int num_rows = 0;
    int num_cols = 0;

    for (int i = 0; i < total_rows; i++) {
        if (strchr(file_content[i], '#') == NULL) double_rows[num_rows++] = i;
    }

    for (int j = 0; j < total_cols; j++) {
        bool empty = true;
        for (int i = 0; i < total_rows; i++) empty = empty && file_content[i][j] != '#';
        if (empty) double_cols[num_cols++] = j;
    }

    // Store positions where galaxies are included
    Pos *positions = malloc(total_rows * total_cols * sizeof(Pos));
    int num_positions = 0;
    for (int i = 0; i < total_rows; i++) {
        for (int j = 0; j < total_cols; j++) {
            if (file_content[i][j] == '#') positions[num_positions++] = (Pos){i, j};
        }
    }

    printf("Part 1 res: %lld\n", solve(positions, num_positions, 1, double_rows, num_rows, double_cols, num_cols));
    printf("Part 2 res: %lld\n", solve(positions, num_positions, 999999, double_rows, num_rows, double_cols, num_cols));
    return 0;
}
