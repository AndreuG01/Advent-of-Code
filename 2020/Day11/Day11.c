#include <ctype.h>
#include <stdbool.h>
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
static int rows, cols;
static const int DIRECTIONS[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

static bool inside(int row, int col) {
    return 0 <= row && row < rows && 0 <= col && col < cols;
}

static int adjacent_seats(int row, int col, int *res) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int r = row + DIRECTIONS[i][0];
        int c = col + DIRECTIONS[i][1];
        if (inside(r, c) && grid[r][c] != '.') res[count++] = r * cols + c;
    }
    return count;
}

static int visible_seats(int row, int col, int *res) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int r = row + DIRECTIONS[i][0];
        int c = col + DIRECTIONS[i][1];
        while (inside(r, c)) {
            if (grid[r][c] != '.') {
                res[count++] = r * cols + c;
                break;
            }
            r += DIRECTIONS[i][0];
            c += DIRECTIONS[i][1];
        }
    }
    return count;
}

static int simulate(int (*neighbours_of)(int, int, int *), int tolerance) {
    // The neighbours of a seat never change, so they are found only once
    int cells = rows * cols;
    int *neighbours = malloc(cells * 8 * sizeof(int));
    int *num_neighbours = calloc(cells, sizeof(int));
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (grid[row][col] != '.') {
                int seat = row * cols + col;
                num_neighbours[seat] = neighbours_of(row, col, neighbours + seat * 8);
            }
        }
    }

    bool *occupied = calloc(cells, sizeof(bool));
    bool *new_occupied = calloc(cells, sizeof(bool));
    int total;
    bool changed = true;
    while (changed) {
        changed = false;
        total = 0;
        for (int seat = 0; seat < cells; seat++) {
            if (grid[seat / cols][seat % cols] == '.') continue;
            int count = 0;
            for (int i = 0; i < num_neighbours[seat]; i++) {
                if (occupied[neighbours[seat * 8 + i]]) count++;
            }
            new_occupied[seat] = (!occupied[seat] && count == 0) || (occupied[seat] && count < tolerance);
            if (new_occupied[seat] != occupied[seat]) changed = true;
            if (new_occupied[seat]) total++;
        }
        memcpy(occupied, new_occupied, cells * sizeof(bool));
    }

    free(neighbours);
    free(num_neighbours);
    free(occupied);
    free(new_occupied);
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    grid = split_lines(file_content, &rows);
    cols = strlen(grid[0]);

    int part_1_res = simulate(adjacent_seats, 4);
    int part_2_res = simulate(visible_seats, 5);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
