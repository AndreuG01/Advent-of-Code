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
    char *cells;
    int rows, cols;
} Grid;

static Grid read_grid(char **lines, int num_lines) {
    Grid grid = {malloc(num_lines * strlen(lines[0])), num_lines, strlen(lines[0])};
    for (int i = 0; i < grid.rows; i++) memcpy(grid.cells + i * grid.cols, lines[i], grid.cols);
    return grid;
}

static void tilt_north(Grid *grid) {
    for (int col = 0; col < grid->cols; col++) {
        int free_row = 0; // First row a rock rolling north can reach
        for (int row = 0; row < grid->rows; row++) {
            char *cell = &grid->cells[row * grid->cols + col];
            if (*cell == '#') {
                free_row = row + 1;
            } else if (*cell == 'O') {
                *cell = '.';
                grid->cells[free_row * grid->cols + col] = 'O';
                free_row++;
            }
        }
    }
}

// Clockwise: after this, the old west side is the new north side
static void rotate(Grid *grid) {
    char *rotated = malloc(grid->rows * grid->cols);
    for (int j = 0; j < grid->cols; j++) {
        for (int i = 0; i < grid->rows; i++) {
            rotated[j * grid->rows + i] = grid->cells[(grid->rows - 1 - i) * grid->cols + j];
        }
    }
    free(grid->cells);
    grid->cells = rotated;
    int rows = grid->rows;
    grid->rows = grid->cols;
    grid->cols = rows;
}

static int total_load(const Grid *grid) {
    int res = 0;
    for (int i = 0; i < grid->rows; i++) {
        for (int j = 0; j < grid->cols; j++) {
            if (grid->cells[i * grid->cols + j] == 'O') res += grid->rows - i;
        }
    }
    return res;
}

static void spin_cycle(Grid *grid) {
    for (int i = 0; i < 4; i++) {
        // North, west, south and east
        tilt_north(grid);
        rotate(grid);
    }
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = split_lines(read_file(argv[1]), &num_lines);

    Grid grid = read_grid(file_content, num_lines);
    tilt_north(&grid);
    int part_1_res = total_load(&grid);

    // The platform ends up repeating itself, so only the position in the loop matters
    long long total_cycles = 1000000000;
    grid = read_grid(file_content, num_lines);
    int size = grid.rows * grid.cols;

    int capacity = 1024;
    char **seen = malloc(capacity * sizeof(char *)); // seen[i] = the platform after i cycles
    int *loads = malloc(capacity * sizeof(int));

    int part_2_res = 0;
    for (int cycle = 0;; cycle++) {
        int start = -1;
        for (int i = 0; i < cycle && start < 0; i++) {
            if (memcmp(seen[i], grid.cells, size) == 0) start = i;
        }
        if (start >= 0) {
            int loop_length = cycle - start;
            part_2_res = loads[start + (total_cycles - start) % loop_length];
            break;
        }

        if (cycle == capacity) {
            capacity *= 2;
            seen = realloc(seen, capacity * sizeof(char *));
            loads = realloc(loads, capacity * sizeof(int));
        }
        seen[cycle] = malloc(size);
        memcpy(seen[cycle], grid.cells, size);
        loads[cycle] = total_load(&grid);
        spin_cycle(&grid);
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
