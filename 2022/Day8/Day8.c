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

static char **trees;
static int rows, columns;

// Walks away from a tree. Returns how many trees are seen, and sets if the view reaches the edge
static int look(int i, int j, int di, int dj, bool *edge) {
    int score = 0;
    int row = i + di;
    int column = j + dj;
    while (row >= 0 && row < rows && column >= 0 && column < columns) {
        score++;
        if (trees[row][column] >= trees[i][j]) return score;
        row += di;
        column += dj;
    }
    *edge = true;
    return score;
}

int main(int argc, char **argv) {
    trees = split_lines(read_file(argv[1]), &rows);
    columns = strlen(trees[0]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            bool edge = false;
            int left = look(i, j, 0, -1, &edge);
            int right = look(i, j, 0, 1, &edge);
            int top = look(i, j, -1, 0, &edge);
            int bottom = look(i, j, 1, 0, &edge);

            int score = left * right * top * bottom;
            if (score > part_2_res) part_2_res = score;
            if (edge) part_1_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
