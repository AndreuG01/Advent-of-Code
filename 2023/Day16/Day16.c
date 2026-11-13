#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

typedef struct {
    int row, col, row_dir, col_dir;
} Beam;

static char **grid;
static int num_rows, num_cols;
static Beam *beams;
static unsigned char *seen;

// Bit of a direction in the seen grid
static unsigned char direction_bit(int row_dir, int col_dir) {
    if (row_dir == -1) return 1;
    if (row_dir == 1) return 2;
    if (col_dir == -1) return 4;
    return 8;
}

static int energized(int start_row, int start_col, int start_row_dir, int start_col_dir) {
    memset(seen, 0, num_rows * num_cols);
    int length = 0;
    beams[length++] = (Beam){start_row, start_col, start_row_dir, start_col_dir};

    while (length > 0) {
        Beam beam = beams[--length];
        if (beam.row < 0 || beam.row >= num_rows || beam.col < 0 || beam.col >= num_cols) continue;
        unsigned char bit = direction_bit(beam.row_dir, beam.col_dir);
        unsigned char *cell = &seen[beam.row * num_cols + beam.col];
        if (*cell & bit) continue;
        *cell |= bit;

        char tile = grid[beam.row][beam.col];
        int row_dir = beam.row_dir;
        int col_dir = beam.col_dir;
        if (tile == '|' && col_dir != 0) {
            beams[length++] = (Beam){beam.row - 1, beam.col, -1, 0};
            beams[length++] = (Beam){beam.row + 1, beam.col, 1, 0};
        } else if (tile == '-' && row_dir != 0) {
            beams[length++] = (Beam){beam.row, beam.col - 1, 0, -1};
            beams[length++] = (Beam){beam.row, beam.col + 1, 0, 1};
        } else {
            if (tile == '/') {
                row_dir = -beam.col_dir;
                col_dir = -beam.row_dir;
            } else if (tile == '\\') {
                row_dir = beam.col_dir;
                col_dir = beam.row_dir;
            }
            beams[length++] = (Beam){beam.row + row_dir, beam.col + col_dir, row_dir, col_dir};
        }
    }

    int res = 0;
    for (int i = 0; i < num_rows * num_cols; i++) res += seen[i] != 0;
    return res;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

int main(int argc, char **argv) {
    grid = split_lines(read_file(argv[1]), &num_rows);
    num_cols = strlen(grid[0]);

    // Every tile is entered at most once per direction, and each entry adds at most 2 beams
    seen = malloc(num_rows * num_cols);
    beams = malloc((num_rows * num_cols * 8 + 8) * sizeof(Beam));

    int part_1_res = energized(0, 0, 0, 1);

    // Part 2: the beam can enter from any edge tile, heading away from that edge
    int part_2_res = 0;
    for (int row = 0; row < num_rows; row++) {
        part_2_res = max(part_2_res, energized(row, 0, 0, 1));
        part_2_res = max(part_2_res, energized(row, num_cols - 1, 0, -1));
    }
    for (int col = 0; col < num_cols; col++) {
        part_2_res = max(part_2_res, energized(0, col, 1, 0));
        part_2_res = max(part_2_res, energized(num_rows - 1, col, -1, 0));
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
