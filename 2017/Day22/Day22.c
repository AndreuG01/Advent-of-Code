#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

// Nodes go clean -> weakened -> infected -> flagged -> clean
enum { CLEAN, WEAKENED, INFECTED, FLAGGED };

// A small hash map from a node to its state, which grows as the walk finds new nodes
typedef struct {
    uint64_t *keys; // 0 is an empty slot
    unsigned char *states;
    size_t capacity, count;
} Nodes;

static uint64_t node_key(int row, int col) {
    return (uint64_t)(uint32_t)(row + (1 << 30)) << 32 | (uint32_t)(col + (1 << 30));
}

static size_t find_slot(const Nodes *nodes, uint64_t key) {
    size_t slot = (key * 0x9E3779B97F4A7C15ULL >> 20) & (nodes->capacity - 1);
    while (nodes->keys[slot] != 0 && nodes->keys[slot] != key) {
        slot = (slot + 1) & (nodes->capacity - 1);
    }
    return slot;
}

static void init_nodes(Nodes *nodes, size_t capacity) {
    nodes->keys = calloc(capacity, sizeof(uint64_t));
    nodes->states = calloc(capacity, 1);
    nodes->capacity = capacity;
    nodes->count = 0;
}

// The state of a node, added as clean the first time
static unsigned char *state_of(Nodes *nodes, int row, int col) {
    if (nodes->count * 2 >= nodes->capacity) {
        Nodes bigger;
        init_nodes(&bigger, nodes->capacity * 2);
        for (size_t i = 0; i < nodes->capacity; i++) {
            if (nodes->keys[i] != 0) {
                size_t slot = find_slot(&bigger, nodes->keys[i]);
                bigger.keys[slot] = nodes->keys[i];
                bigger.states[slot] = nodes->states[i];
            }
        }
        bigger.count = nodes->count;
        free(nodes->keys);
        free(nodes->states);
        *nodes = bigger;
    }
    uint64_t key = node_key(row, col);
    size_t slot = find_slot(nodes, key);
    if (nodes->keys[slot] == 0) {
        nodes->keys[slot] = key;
        nodes->count++;
    }
    return &nodes->states[slot];
}

static void load_nodes(Nodes *nodes, char **lines, int count) {
    init_nodes(nodes, 1 << 12);
    for (int row = 0; row < count; row++) {
        for (int col = 0; lines[row][col] != '\0'; col++) {
            if (lines[row][col] == '#') *state_of(nodes, row, col) = INFECTED;
        }
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int count;
    char **lines = split_lines(file_content, &count);
    int start_row = count / 2;
    int start_col = strlen(lines[0]) / 2;

    int part_1_res = 0;
    int part_2_res = 0;

    Nodes nodes;
    load_nodes(&nodes, lines, count);
    int row = start_row, col = start_col;
    int d_row = -1, d_col = 0;
    for (int i = 0; i < 10000; i++) {
        unsigned char *state = state_of(&nodes, row, col);
        int old_row = d_row;
        if (*state == INFECTED) {
            d_row = d_col; // right
            d_col = -old_row;
            *state = CLEAN;
        } else {
            d_row = -d_col; // left
            d_col = old_row;
            *state = INFECTED;
            part_1_res++;
        }
        row += d_row;
        col += d_col;
    }

    // Part 2: four states instead of two
    load_nodes(&nodes, lines, count);
    row = start_row;
    col = start_col;
    d_row = -1;
    d_col = 0;
    for (int i = 0; i < 10000000; i++) {
        unsigned char *state = state_of(&nodes, row, col);
        int old_row = d_row;
        if (*state == CLEAN) {
            d_row = -d_col; // left
            d_col = old_row;
        } else if (*state == INFECTED) {
            d_row = d_col; // right
            d_col = -old_row;
        } else if (*state == FLAGGED) {
            d_row = -d_row; // back
            d_col = -d_col;
        } else {
            part_2_res++; // a weakened node becomes infected
        }
        *state = (*state + 1) % 4;
        row += d_row;
        col += d_col;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
