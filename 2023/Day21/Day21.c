#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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

#define OFFSET 1000000

typedef struct {
    int row, col;
} Pos;

// Open addressing hash set of positions. A key of 0 means the slot is free
typedef struct {
    uint64_t *slots;
    uint64_t capacity, length;
} PosSet;

static const Pos directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

static uint64_t slot_of(const PosSet *set, uint64_t key) {
    uint64_t slot = (key * 0x9E3779B97F4A7C15ULL >> 20) & (set->capacity - 1);
    while (set->slots[slot] != 0 && set->slots[slot] != key) slot = (slot + 1) & (set->capacity - 1);
    return slot;
}

// Returns false if the position was already in the set
static bool insert(PosSet *set, Pos pos) {
    if (set->length * 10 >= set->capacity * 7) {
        PosSet bigger = {calloc(set->capacity * 2, sizeof(uint64_t)), set->capacity * 2, set->length};
        for (uint64_t i = 0; i < set->capacity; i++) {
            if (set->slots[i] != 0) bigger.slots[slot_of(&bigger, set->slots[i])] = set->slots[i];
        }
        free(set->slots);
        *set = bigger;
    }
    uint64_t key = (uint64_t)(pos.row + OFFSET) << 32 | (uint64_t)(pos.col + OFFSET);
    uint64_t slot = slot_of(set, key);
    if (set->slots[slot] == key) return false;
    set->slots[slot] = key;
    set->length++;
    return true;
}

static int euclid(int value, int size) {
    return (value % size + size) % size;
}

// The map repeats forever, and the frontier grows in a regular way: the plots
// reachable every two map widths follow a quadratic. Walks until the second
// differences settle, then extends the sequence up to the target
static long long infinite_counts(char **grid, int num_rows, int num_cols, Pos start, long long target) {
    long long period = 2 * num_rows;
    long long remainder = target % period;

    PosSet visited = {calloc(1 << 16, sizeof(uint64_t)), 1 << 16, 0};
    insert(&visited, start);

    int frontier_capacity = 1024;
    Pos *frontier = malloc(frontier_capacity * sizeof(Pos));
    Pos *new_frontier = malloc(frontier_capacity * sizeof(Pos));
    int frontier_length = 1;
    frontier[0] = start;

    long long reached[2] = {1, 0}; // Plots first reached at an even and at an odd number of steps
    long long values[4096];
    int num_values = 0;
    long long step = 0;
    while (true) {
        if (step % period == remainder) {
            values[num_values++] = reached[step % 2];
            if (step == target) return values[num_values - 1];
            if (num_values >= 5) {
                long long *v = values + num_values - 5; // The last 5 values give the last 3 second differences
                long long first_diff = v[4] - v[3];
                long long second_diff_1 = v[4] - 2 * v[3] + v[2];
                long long second_diff_2 = v[3] - 2 * v[2] + v[1];
                long long second_diff_3 = v[2] - 2 * v[1] + v[0];
                if (second_diff_1 == second_diff_2 && second_diff_1 == second_diff_3) {
                    long long remaining = (target - step) / period;
                    return v[4] + remaining * first_diff + second_diff_1 * remaining * (remaining + 1) / 2;
                }
            }
        }

        step++;
        int new_length = 0;
        for (int i = 0; i < frontier_length; i++) {
            for (int d = 0; d < 4; d++) {
                Pos new_pos = {frontier[i].row + directions[d].row, frontier[i].col + directions[d].col};
                char tile = grid[euclid(new_pos.row, num_rows)][euclid(new_pos.col, num_cols)];
                if (tile != '#' && insert(&visited, new_pos)) {
                    if (new_length == frontier_capacity) {
                        frontier_capacity *= 2;
                        frontier = realloc(frontier, frontier_capacity * sizeof(Pos));
                        new_frontier = realloc(new_frontier, frontier_capacity * sizeof(Pos));
                    }
                    new_frontier[new_length++] = new_pos;
                }
            }
        }
        reached[step % 2] += new_length;
        Pos *swap = frontier;
        frontier = new_frontier;
        new_frontier = swap;
        frontier_length = new_length;
    }
}

int main(int argc, char **argv) {
    int num_rows;
    char **file_content = split_lines(read_file(argv[1]), &num_rows);
    int num_cols = strlen(file_content[0]);

    Pos start = {0, 0};
    for (int i = 0; i < num_rows; i++) {
        char *found = strchr(file_content[i], 'S');
        if (found != NULL) start = (Pos){i, found - file_content[i]};
    }

    // The example asks for 6 steps instead of 64
    bool example = strstr(argv[1], "example") != NULL;
    int steps = example ? 6 : 64;

    bool *reachable = calloc(num_rows * num_cols, sizeof(bool));
    bool *new_reachable = malloc(num_rows * num_cols * sizeof(bool));
    reachable[start.row * num_cols + start.col] = true;
    for (int step = 0; step < steps; step++) {
        memset(new_reachable, 0, num_rows * num_cols * sizeof(bool));
        for (int row = 0; row < num_rows; row++) {
            for (int col = 0; col < num_cols; col++) {
                if (!reachable[row * num_cols + col]) continue;
                for (int d = 0; d < 4; d++) {
                    int new_row = row + directions[d].row;
                    int new_col = col + directions[d].col;
                    if (0 <= new_row && new_row < num_rows && 0 <= new_col && new_col < num_cols
                        && file_content[new_row][new_col] != '#') {
                        new_reachable[new_row * num_cols + new_col] = true;
                    }
                }
            }
        }
        bool *swap = reachable;
        reachable = new_reachable;
        new_reachable = swap;
    }

    int part_1_res = 0;
    for (int i = 0; i < num_rows * num_cols; i++) part_1_res += reachable[i];

    // The example gives the result for 5000 steps
    long long part_2_res = infinite_counts(file_content, num_rows, num_cols, start, example ? 5000 : 26501365);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
