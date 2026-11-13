#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static char **grid;
static int rows;

static long long count_trees(int right, int down) {
    long long trees = 0;
    int col = 0;
    for (int row = 0; row < rows; row += down) {
        if (grid[row][col % strlen(grid[row])] == '#') trees++;  // the pattern repeats to the right
        col += right;
    }
    return trees;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    grid = split_lines(file_content, &rows);

    long long part_1_res = count_trees(3, 1);
    long long part_2_res = 1;

    int slopes[5][2] = {{1, 1}, {3, 1}, {5, 1}, {7, 1}, {1, 2}};
    for (int i = 0; i < 5; i++) {
        part_2_res *= count_trees(slopes[i][0], slopes[i][1]);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
