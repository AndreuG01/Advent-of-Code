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

static char **grid;
static int rows, columns;

static int height(char c) {
    if (c == 'S') return 'a';
    if (c == 'E') return 'z';
    return c;
}

// Breadth first search. It goes backwards from the end, so both parts can start from E:
// going from a to b backwards is a forwards step from b to a
static int shortest_path(int start, const bool *goals) {
    bool *visited = calloc(rows * columns, sizeof(bool));
    int *cost = calloc(rows * columns, sizeof(int));
    int *queue = malloc(rows * columns * sizeof(int));
    int head = 0, tail = 0;
    int res = -1;
    const int DI[] = {1, -1, 0, 0};
    const int DJ[] = {0, 0, 1, -1};

    visited[start] = true;
    queue[tail++] = start;
    while (head < tail) {
        int curr = queue[head++];
        if (goals[curr]) {
            res = cost[curr];
            break;
        }
        int i = curr / columns;
        int j = curr % columns;
        for (int k = 0; k < 4; k++) {
            int x = i + DI[k];
            int y = j + DJ[k];
            if (x < 0 || x >= rows || y < 0 || y >= columns || visited[x * columns + y]) continue;
            if (height(grid[i][j]) <= height(grid[x][y]) + 1) {
                visited[x * columns + y] = true;
                cost[x * columns + y] = cost[curr] + 1;
                queue[tail++] = x * columns + y;
            }
        }
    }
    free(visited);
    free(cost);
    free(queue);
    return res;
}

int main(int argc, char **argv) {
    grid = split_lines(read_file(argv[1]), &rows);
    columns = strlen(grid[0]);

    int end = 0;
    bool *start = calloc(rows * columns, sizeof(bool));
    bool *lowest = calloc(rows * columns, sizeof(bool));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (grid[i][j] == 'S') start[i * columns + j] = true;
            if (grid[i][j] == 'E') end = i * columns + j;
            if (height(grid[i][j]) == 'a') lowest[i * columns + j] = true;
        }
    }

    int part_1_res = shortest_path(end, start);
    int part_2_res = shortest_path(end, lowest);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
