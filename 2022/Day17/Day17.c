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

#define WIDE 7
#define PROFILE_ROWS 32

typedef struct {
    int num_cells;
    int cells[5][2];
} Rock;

// Each rock as its cells, from its bottom left corner
static const Rock ROCKS[5] = {
    {4, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
    {5, {{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}}},
    {5, {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}}},
    {4, {{0, 0}, {0, 1}, {0, 2}, {0, 3}}},
    {4, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},
};

typedef struct {
    int rock, jet;
    unsigned char profile[PROFILE_ROWS];
    long long rock_num;
    int height;
} State;

static unsigned char *chamber;  // every row is a bitmask of its cells
static int height;
static int capacity;

static bool fits(const Rock *rock, int x, int y) {
    for (int i = 0; i < rock->num_cells; i++) {
        int cell_x = rock->cells[i][0] + x;
        int cell_y = rock->cells[i][1] + y;
        if (cell_x < 0 || cell_x >= WIDE || cell_y < 0) return false;
        if (cell_y < height && (chamber[cell_y] & (1 << cell_x))) return false;
    }
    return true;
}

static long long tower_height(const char *jets, long long total_rocks) {
    int num_jets = strlen(jets);
    capacity = 1024;
    chamber = realloc(chamber, capacity);
    height = 0;

    // Few states are seen before a cycle appears, so a list is enough
    int seen_capacity = 1024;
    int num_seen = 0;
    State *seen = malloc(seen_capacity * sizeof(State));

    long long rock_num = 0;
    long long skipped_height = 0;
    int jet = 0;

    while (rock_num < total_rocks) {
        const Rock *rock = &ROCKS[rock_num % 5];
        int x = 2, y = height + 3;
        while (true) {
            int push = jets[jet] == '>' ? 1 : -1;
            jet = (jet + 1) % num_jets;
            if (fits(rock, x + push, y)) x += push;
            if (!fits(rock, x, y - 1)) break;
            y--;
        }
        for (int i = 0; i < rock->num_cells; i++) {
            int cell_y = y + rock->cells[i][1];
            while (height <= cell_y) {
                if (height == capacity) {
                    capacity *= 2;
                    chamber = realloc(chamber, capacity);
                }
                chamber[height++] = 0;
            }
            chamber[cell_y] |= 1 << (x + rock->cells[i][0]);
        }
        rock_num++;

        // Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
        if (skipped_height == 0 && height >= PROFILE_ROWS) {
            const unsigned char *profile = chamber + height - PROFILE_ROWS;
            int rock_index = rock_num % 5;
            int found = -1;
            for (int i = 0; i < num_seen; i++) {
                if (seen[i].rock == rock_index && seen[i].jet == jet && memcmp(seen[i].profile, profile, PROFILE_ROWS) == 0) {
                    found = i;
                    break;
                }
            }
            if (found >= 0) {
                long long cycle_rocks = rock_num - seen[found].rock_num;
                long long cycle_height = height - seen[found].height;
                long long cycles = (total_rocks - rock_num) / cycle_rocks;
                rock_num += cycles * cycle_rocks;
                skipped_height = cycles * cycle_height;
            } else {
                if (num_seen == seen_capacity) {
                    seen_capacity *= 2;
                    seen = realloc(seen, seen_capacity * sizeof(State));
                }
                State *state = &seen[num_seen++];
                state->rock = rock_index;
                state->jet = jet;
                memcpy(state->profile, profile, PROFILE_ROWS);
                state->rock_num = rock_num;
                state->height = height;
            }
        }
    }
    free(seen);
    return height + skipped_height;
}

int main(int argc, char **argv) {
    const char *jets = read_file(argv[1]);

    long long part_1_res = tower_height(jets, 2022);
    long long part_2_res = tower_height(jets, 1000000000000LL);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
