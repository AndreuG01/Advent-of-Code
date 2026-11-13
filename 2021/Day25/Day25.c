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

static char **sea_floor;
static int num_rows, num_columns;
static int *moves;

static int move_herd(char herd, int row_step, int column_step) {
    // Moves everybody of one herd at once. Returns if anybody moved.
    int amount = 0;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_columns; j++) {
            int next_row = (i + row_step) % num_rows;
            int next_column = (j + column_step) % num_columns;
            if (sea_floor[i][j] == herd && sea_floor[next_row][next_column] == '.') {
                moves[amount * 4] = i;
                moves[amount * 4 + 1] = j;
                moves[amount * 4 + 2] = next_row;
                moves[amount * 4 + 3] = next_column;
                amount++;
            }
        }
    }
    for (int i = 0; i < amount; i++) {
        sea_floor[moves[i * 4]][moves[i * 4 + 1]] = '.';
        sea_floor[moves[i * 4 + 2]][moves[i * 4 + 3]] = herd;
    }
    return amount > 0;
}

int main(int argc, char **argv) {
    sea_floor = read_lines(argv[1], &num_rows);
    num_columns = strlen(sea_floor[0]);
    moves = malloc((size_t)num_rows * num_columns * 4 * sizeof(int));

    int part_1_res = 1;
    int part_2_res = 0;  // Day 25 has no puzzle for part 2

    while (1) {
        int moved_east = move_herd('>', 0, 1);
        int moved_south = move_herd('v', 1, 0);
        if (!moved_east && !moved_south) break;
        part_1_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
