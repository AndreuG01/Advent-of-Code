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

static char **valley;
static int rows, columns;

static int mod(int a, int b) {
    return ((a % b) + b) % b;
}

static bool is_free(int row, int column, int time) {
    // The blizzards never change, so look back in the map instead of moving them
    if (row < 0 || row >= rows || valley[row][column] == '#') return false;
    if (row == 0 || row == rows - 1) return true;  // the blizzards never reach the entrance and the exit

    int height = rows - 2;
    int width = columns - 2;
    int r = row - 1;
    int c = column - 1;
    if (valley[row][1 + mod(c - time, width)] == '>') return false;
    if (valley[row][1 + mod(c + time, width)] == '<') return false;
    if (valley[1 + mod(r - time, height)][column] == 'v') return false;
    if (valley[1 + mod(r + time, height)][column] == '^') return false;
    return true;
}

// Breadth first search, minute by minute. Returns the minute of arrival.
static int travel(int start_row, int start_column, int goal_row, int goal_column, int time) {
    const int MOVES[5][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    bool *positions = calloc(rows * columns, sizeof(bool));
    bool *next_positions = calloc(rows * columns, sizeof(bool));
    positions[start_row * columns + start_column] = true;

    while (true) {
        time++;
        memset(next_positions, 0, rows * columns * sizeof(bool));
        for (int row = 0; row < rows; row++) {
            for (int column = 0; column < columns; column++) {
                if (!positions[row * columns + column]) continue;
                for (int k = 0; k < 5; k++) {
                    int next_row = row + MOVES[k][0];
                    int next_column = column + MOVES[k][1];
                    if (is_free(next_row, next_column, time)) next_positions[next_row * columns + next_column] = true;
                }
            }
        }
        if (next_positions[goal_row * columns + goal_column]) break;
        bool *swap = positions;
        positions = next_positions;
        next_positions = swap;
    }
    free(positions);
    free(next_positions);
    return time;
}

int main(int argc, char **argv) {
    valley = split_lines(read_file(argv[1]), &rows);
    columns = strlen(valley[0]);

    int start = strchr(valley[0], '.') - valley[0];
    int goal = strchr(valley[rows - 1], '.') - valley[rows - 1];

    int part_1_res = travel(0, start, rows - 1, goal, 0);
    int back = travel(rows - 1, goal, 0, start, part_1_res);
    int part_2_res = travel(0, start, rows - 1, goal, back);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
