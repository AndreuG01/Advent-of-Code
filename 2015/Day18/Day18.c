#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 128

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
    text[size] = 0;
    fclose(file);
    return text;
}

static char start[MAX_SIZE][MAX_SIZE];
static int max_i = 0;
static int max_j = 0;

static void turn_on_corners(char grid[MAX_SIZE][MAX_SIZE]) {
    grid[0][0] = grid[0][max_j - 1] = grid[max_i - 1][0] = grid[max_i - 1][max_j - 1] = '#';
}

static int neighbors_on(char grid[MAX_SIZE][MAX_SIZE], int i, int j) {
    int on = 0;
    for (int ni = i - 1; ni <= i + 1; ni++) {
        for (int nj = j - 1; nj <= j + 1; nj++) {
            if (ni < 0 || nj < 0 || ni >= max_i || nj >= max_j || (ni == i && nj == j)) continue;
            if (grid[ni][nj] == '#') on++;
        }
    }
    return on;
}

static int simulate(int turns, bool stuck_corners) {
    static char grid[MAX_SIZE][MAX_SIZE];
    static char next[MAX_SIZE][MAX_SIZE];
    memcpy(grid, start, sizeof(grid)); // Work on a copy so each part starts from the input
    if (stuck_corners) turn_on_corners(grid);

    for (int turn = 0; turn < turns; turn++) {
        // All lights change at the same time, so build the next grid apart
        for (int i = 0; i < max_i; i++) {
            for (int j = 0; j < max_j; j++) {
                int on = neighbors_on(grid, i, j);
                if (grid[i][j] == '#') next[i][j] = on == 2 || on == 3 ? '#' : '.';
                else next[i][j] = on == 3 ? '#' : '.';
            }
        }
        memcpy(grid, next, sizeof(grid));
        if (stuck_corners) turn_on_corners(grid);
    }

    int total = 0;
    for (int i = 0; i < max_i; i++) {
        for (int j = 0; j < max_j; j++) {
            if (grid[i][j] == '#') total++;
        }
    }
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        max_j = strlen(line);
        memcpy(start[max_i++], line, max_j);
    }

    bool is_example = strstr(argv[1], "example") != NULL;
    printf("Part 1 res: %d\n", simulate(is_example ? 4 : 100, false));
    printf("Part 2 res: %d\n", simulate(is_example ? 5 : 100, true));
    return 0;
}
