#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

static char **grid;
static int rows, cols;
static int *destinations;  // destinations[cell] is the last trailhead that reached that 9
static int trailhead;
static int reached;

// Returns how many paths reach a 9 from (x, y), noting which 9s they end in
static int find_all_paths(int x, int y) {
    if (grid[x][y] == '9') {
        if (destinations[x * cols + y] != trailhead) {
            destinations[x * cols + y] = trailhead;
            reached++;
        }
        return 1;
    }
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int paths = 0;
    for (int i = 0; i < 4; i++) {
        int nx = x + offsets[i][0], ny = y + offsets[i][1];
        if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && grid[nx][ny] - grid[x][y] == 1) {
            paths += find_all_paths(nx, ny);
        }
    }
    return paths;
}

int main(int argc, char **argv) {
    grid = read_lines(argv[1], &rows);
    cols = strlen(grid[0]);
    destinations = calloc(rows * cols, sizeof(int));

    int part_1_res = 0;
    int part_2_res = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == '0') {
                trailhead++;
                reached = 0;
                part_2_res += find_all_paths(i, j);
                part_1_res += reached;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
