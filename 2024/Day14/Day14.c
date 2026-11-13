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

#define MAX_SIZE 128

typedef struct {
    int x, y;
} Pos;

static int num_rows, num_cols;
static int grid[MAX_SIZE][MAX_SIZE];
static Pos stack[MAX_SIZE * MAX_SIZE];

static void print_grid(const Pos *positions, int count) {
    static int pos_dict[MAX_SIZE][MAX_SIZE];
    for (int i = 0; i < count; i++) pos_dict[positions[i].x][positions[i].y]++;
    for (int x = 0; x < num_rows; x++) {
        for (int y = 0; y < num_cols; y++) {
            if (pos_dict[x][y] > 0) printf("%d", pos_dict[x][y]);
            else printf(".");
        }
        printf("\n");
    }
}

static ll part_1(const Pos *final_positions, int count) {
    ll first = 0, second = 0, third = 0, fourth = 0;
    for (int i = 0; i < count; i++) {
        int x = final_positions[i].x, y = final_positions[i].y;
        if (x < num_rows / 2 && y < num_cols / 2) first++;
        if (x > num_rows / 2 && y < num_cols / 2) second++;
        if (x < num_rows / 2 && y > num_cols / 2) third++;
        if (x > num_rows / 2 && y > num_cols / 2) fourth++;
    }
    return first * second * third * fourth;
}

static int get_connected_components(const Pos *positions, int robots) {
    memset(grid, 0, sizeof(grid));
    for (int i = 0; i < robots; i++) grid[positions[i].x][positions[i].y] = 1;

    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int count = 0;
    for (int i = 0; i < robots; i++) {
        if (grid[positions[i].x][positions[i].y] != 1) continue;
        count++;
        // Visited cells are marked with a 2
        int stack_size = 0;
        stack[stack_size++] = positions[i];
        grid[positions[i].x][positions[i].y] = 2;
        while (stack_size > 0) {
            Pos curr = stack[--stack_size];
            for (int o = 0; o < 4; o++) {
                int nr = curr.x + offsets[o][0], nc = curr.y + offsets[o][1];
                if (nr >= 0 && nr < num_rows && nc >= 0 && nc < num_cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    stack[stack_size++] = (Pos){nr, nc};
                }
            }
        }
    }
    return count;
}

int main(int argc, char **argv) {
    int robots;
    char **file_content = read_lines(argv[1], &robots);

    Pos *positions = malloc(sizeof(Pos) * robots);
    Pos *velocities = malloc(sizeof(Pos) * robots);
    for (int i = 0; i < robots; i++) {
        int y, x, vy, vx;
        sscanf(file_content[i], "p=%d,%d v=%d,%d", &y, &x, &vy, &vx);
        positions[i] = (Pos){x, y};
        velocities[i] = (Pos){vx, vy};
        if (x + 1 > num_rows) num_rows = x + 1;
        if (y + 1 > num_cols) num_cols = y + 1;
    }

    int num_steps = 10000;
    ll part_1_res = 0;
    int part_2_res = 0;
    int part_2_count = 0;
    for (int i = 0; i < num_steps; i++) {
        for (int robot = 0; robot < robots; robot++) {
            positions[robot].x = ((positions[robot].x + velocities[robot].x) % num_rows + num_rows) % num_rows;
            positions[robot].y = ((positions[robot].y + velocities[robot].y) % num_cols + num_cols) % num_cols;
        }
        if (i == 99) part_1_res = part_1(positions, robots);
        if (get_connected_components(positions, robots) <= 300) {  // 300 found by trial and error
            part_2_res = i + 1;
            part_2_count = robots;
            break;
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    print_grid(positions, part_2_count);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
