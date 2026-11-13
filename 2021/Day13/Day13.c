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

static const char *FONT[][2] = {
    {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"}, {".##.#..##...#...#..#.##.", "C"},
    {"#####...###.#...#...####", "E"}, {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
    {"#..##..######..##..##..#", "H"}, {"..##...#...#...##..#.##.", "J"}, {"#..##.#.##..#.#.#.#.#..#", "K"},
    {"#...#...#...#...#...####", "L"}, {".##.#..##..##..##..#.##.", "O"}, {"###.#..##..####.#...#...", "P"},
    {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"}, {"#..##..##..##..##..#.##.", "U"},
    {"####...#..#..#..#...####", "Z"},
};

static int **matrix;
static int biggest_row, biggest_column;

static void fold_matrix(char axis, int fold_coordinate) {
    if (axis == 'y') {
        // Horizontal fold
        int corresponding_row = fold_coordinate - 1;
        for (int row = fold_coordinate + 1; row < biggest_row; row++) {
            for (int column = 0; column < biggest_column; column++) {
                if (matrix[row][column] == 1) matrix[corresponding_row][column] = 1;
            }
            corresponding_row--;
        }
        for (int row = fold_coordinate; row < biggest_row; row++) {
            memset(matrix[row], 0, biggest_column * sizeof(int));
        }
    } else {
        // Vertical fold
        for (int row = 0; row < biggest_row; row++) {
            int corresponding_column = fold_coordinate - 1;
            for (int column = fold_coordinate + 1; column < biggest_column; column++) {
                if (matrix[row][column] == 1) matrix[row][corresponding_column] = 1;
                corresponding_column--;
            }
            for (int column = fold_coordinate; column < biggest_column; column++) matrix[row][column] = 0;
        }
    }
}

static void read_letters(char *letters) {
    // The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
    int amount = 0;
    for (int start = 0; start < biggest_column - 3; start += 5) {
        char shape[25];
        int lit = 0;
        for (int i = 0; i < 24; i++) {
            shape[i] = matrix[i / 4][start + i % 4] == 1 ? '#' : '.';
            lit = lit || shape[i] == '#';
        }
        shape[24] = '\0';
        if (!lit) continue;

        char letter = '?';
        for (size_t i = 0; i < sizeof(FONT) / sizeof(FONT[0]); i++) {
            if (strcmp(FONT[i][0], shape) == 0) letter = FONT[i][1][0];
        }
        letters[amount++] = letter;
    }
    letters[amount] = '\0';
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // A white line separates the coordinates and the fold instructions
    int separator = 0;
    while (file_content[separator][0] != '\0') separator++;

    for (int i = 0; i < separator; i++) {
        int column, row;
        sscanf(file_content[i], "%d,%d", &column, &row);
        if (column + 1 > biggest_column) biggest_column = column + 1;
        if (row + 1 > biggest_row) biggest_row = row + 1;
    }

    matrix = malloc(biggest_row * sizeof(int *));
    for (int row = 0; row < biggest_row; row++) matrix[row] = calloc(biggest_column, sizeof(int));
    for (int i = 0; i < separator; i++) {
        int column, row;
        sscanf(file_content[i], "%d,%d", &column, &row);
        matrix[row][column] = 1;
    }

    int part_1_res = 0;
    for (int i = separator + 1; i < num_lines; i++) {
        char axis;
        int value;
        sscanf(file_content[i], "fold along %c=%d", &axis, &value);
        fold_matrix(axis, value);
        if (i == separator + 1) {
            for (int row = 0; row < biggest_row; row++) {
                for (int column = 0; column < biggest_column; column++) part_1_res += matrix[row][column];
            }
        }
    }

    char part_2_res[64];
    read_letters(part_2_res);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
