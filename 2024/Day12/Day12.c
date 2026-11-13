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
static int *region_of;  // Id of the region of every cell, 0 if not visited yet
static int *stack;
static int *region;     // The cells of the current region
static int region_size;

static bool in_region(int x, int y, int id) {
    return x >= 0 && x < rows && y >= 0 && y < cols && region_of[x * cols + y] == id;
}

static int get_perimeter(int id) {
    int perimeter = 0;
    for (int i = 0; i < region_size; i++) {
        int x = region[i] / cols, y = region[i] % cols;
        int count = in_region(x - 1, y, id) + in_region(x + 1, y, id) + in_region(x, y - 1, id) + in_region(x, y + 1, id);
        perimeter += 4 - count;
    }
    return perimeter;
}

static int get_sides(int id) {
    // A polygon has as many sides as corners, so count the corners of every
    // cell. Looking at two perpendicular neighbours (and the cell diagonal to
    // both): if neither is in the region it is an outer corner, and if both
    // are but the diagonal isn't it is an inner corner.
    int corners = 0;
    int offsets[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (int i = 0; i < region_size; i++) {
        int x = region[i] / cols, y = region[i] % cols;
        for (int o = 0; o < 4; o++) {
            int dx = offsets[o][0], dy = offsets[o][1];
            bool side_a = in_region(x + dx, y, id);
            bool side_b = in_region(x, y + dy, id);
            bool diagonal = in_region(x + dx, y + dy, id);
            if (!side_a && !side_b) corners++;
            else if (side_a && side_b && !diagonal) corners++;
        }
    }
    return corners;
}

static void dfs(int x, int y, int id) {
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int stack_size = 0;
    stack[stack_size++] = x * cols + y;
    region_of[x * cols + y] = id;
    region_size = 0;
    while (stack_size > 0) {
        int cell = stack[--stack_size];
        region[region_size++] = cell;
        int cx = cell / cols, cy = cell % cols;
        for (int o = 0; o < 4; o++) {
            int nx = cx + offsets[o][0], ny = cy + offsets[o][1];
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && region_of[nx * cols + ny] == 0 && grid[nx][ny] == grid[x][y]) {
                region_of[nx * cols + ny] = id;
                stack[stack_size++] = nx * cols + ny;
            }
        }
    }
}

int main(int argc, char **argv) {
    grid = read_lines(argv[1], &rows);
    cols = strlen(grid[0]);
    region_of = calloc(rows * cols, sizeof(int));
    stack = malloc(sizeof(int) * rows * cols);
    region = malloc(sizeof(int) * rows * cols);

    ll part_1_res = 0;
    ll part_2_res = 0;
    int id = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (region_of[r * cols + c] != 0) continue;
            id++;
            dfs(r, c, id);
            part_1_res += (ll)region_size * get_perimeter(id);
            part_2_res += (ll)region_size * get_sides(id);
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
