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

static int directions[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
static char **file_content;
static int bounds_x, bounds_y, start_x, start_y;
static int *turns;  // turns[state] is the last attempt that turned in that state
static int attempt;

static bool gets_stuck(int extra_x, int extra_y) {
    int x = start_x, y = start_y, dir_idx = 0;
    attempt++;
    // Remembering the state only when the guard turns is enough to spot a loop
    while (true) {
        int nx = x + directions[dir_idx][0], ny = y + directions[dir_idx][1];
        if (nx < 0 || nx > bounds_x || ny < 0 || ny > bounds_y) return false;
        if (file_content[ny][nx] == '#' || (nx == extra_x && ny == extra_y)) {
            int state = (y * (bounds_x + 1) + x) * 4 + dir_idx;
            if (turns[state] == attempt) return true;
            turns[state] = attempt;
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
        }
    }
}

int main(int argc, char **argv) {
    int num_lines;
    file_content = read_lines(argv[1], &num_lines);
    bounds_y = num_lines - 1;
    bounds_x = strlen(file_content[0]) - 1;
    int cells = (bounds_x + 1) * (bounds_y + 1);
    turns = calloc(cells * 4, sizeof(int));

    for (int i = 0; i <= bounds_y; i++) {
        char *found = strchr(file_content[i], '^');
        if (found != NULL) {
            start_y = i;
            start_x = found - file_content[i];
        }
    }

    bool *visited = calloc(cells, sizeof(bool));
    visited[start_y * (bounds_x + 1) + start_x] = true;
    int x = start_x, y = start_y, dir_idx = 0;
    while (true) {
        int nx = x + directions[dir_idx][0], ny = y + directions[dir_idx][1];
        if (nx < 0 || nx > bounds_x || ny < 0 || ny > bounds_y) break;
        if (file_content[ny][nx] == '#') {
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
            visited[y * (bounds_x + 1) + x] = true;
        }
    }
    int part_1_res = 0;
    for (int cell = 0; cell < cells; cell++) {
        if (visited[cell]) part_1_res++;
    }
    printf("Part 1 res: %d\n", part_1_res);

    // Part 2: an extra obstruction only changes the route if the guard would
    // walk into it, so the only candidates are the cells of the original route.
    int part_2_res = 0;
    for (int cell = 0; cell < cells; cell++) {
        int cx = cell % (bounds_x + 1), cy = cell / (bounds_x + 1);
        if (visited[cell] && (cx != start_x || cy != start_y) && gets_stuck(cx, cy)) part_2_res++;
    }
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
