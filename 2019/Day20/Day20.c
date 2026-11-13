#include <ctype.h>
#include <inttypes.h>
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
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

#define MAX_LABELS 128

typedef struct {
    char name[3];
    int cells[2];
    int count;
} Label;

typedef struct {
    int cell;
    int level;
    int steps;
} Step;

static char **grid;
static int width = 0;
static int height = 0;

// Cells are numbers: y * width + x
static Label labels[MAX_LABELS];
static int label_count = 0;

// portal_targets[cell] = where it leads, or -1. portal_changes[cell] = how the level changes
static int *portal_targets;
static int *portal_changes;
static int portal_count = 0;

static void add_label(char first, char second, int cell) {
    for (int i = 0; i < label_count; i++) {
        if (labels[i].name[0] == first && labels[i].name[1] == second) {
            labels[i].cells[labels[i].count++] = cell;
            return;
        }
    }
    labels[label_count++] = (Label){{first, second, 0}, {cell, 0}, 1};
}

static Label *find_label(const char *name) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) return &labels[i];
    }
    return NULL;
}

static bool is_outer(int cell) {
    int x = cell % width;
    int y = cell / width;
    return x == 2 || y == 2 || x == width - 3 || y == height - 3;
}

static int shortest_path(bool recursive, int start, int end) {
    int cells = width * height;
    int levels = portal_count + 1;
    bool *seen = calloc((size_t)cells * levels, sizeof(bool));
    size_t capacity = 1 << 16;
    Step *queue = malloc(capacity * sizeof(Step));
    size_t head = 0, tail = 0;
    queue[tail++] = (Step){start, 0, 0};
    seen[start] = true;
    int result = 0;
    while (head < tail) {
        Step current = queue[head++];
        if (current.cell == end && current.level == 0) {
            result = current.steps;
            break;
        }
        int x = current.cell % width;
        int y = current.cell / width;
        int moves[5][2];
        int move_count = 0;
        const int NEXT[4][2] = {{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}};
        for (int i = 0; i < 4; i++) {
            if (grid[NEXT[i][1]][NEXT[i][0]] == '.') {
                moves[move_count][0] = NEXT[i][1] * width + NEXT[i][0];
                moves[move_count][1] = current.level;
                move_count++;
            }
        }
        int target = portal_targets[current.cell];
        if (target >= 0) {
            int new_level = current.level + portal_changes[current.cell];
            if (!recursive) {
                moves[move_count][0] = target;
                moves[move_count][1] = 0;
                move_count++;
            } else if (0 <= new_level && new_level <= portal_count) {
                moves[move_count][0] = target;
                moves[move_count][1] = new_level;
                move_count++;
            }
        }
        for (int i = 0; i < move_count; i++) {
            size_t state = (size_t)moves[i][1] * cells + moves[i][0];
            if (seen[state]) continue;
            seen[state] = true;
            if (tail == capacity) {
                capacity *= 2;
                queue = realloc(queue, capacity * sizeof(Step));
            }
            queue[tail++] = (Step){moves[i][0], moves[i][1], current.steps + 1};
        }
    }
    free(seen);
    free(queue);
    return result;
}

int main(int argc, char **argv) {
    // Not trimmed on the left: the first lines start with spaces that matter
    char *file_content = read_file(argv[1]);
    size_t size = strlen(file_content);
    while (size > 0 && file_content[size - 1] == '\n') file_content[--size] = '\0';

    char *lines[256];
    for (char *line = file_content; line != NULL;) {
        lines[height++] = line;
        char *end = strchr(line, '\n');
        if (end != NULL) *end++ = '\0';
        if ((int)strlen(lines[height - 1]) > width) width = strlen(lines[height - 1]);
        line = end;
    }
    grid = malloc(height * sizeof(char *));
    for (int y = 0; y < height; y++) {
        grid[y] = malloc(width + 1);
        memset(grid[y], ' ', width);
        memcpy(grid[y], lines[y], strlen(lines[y]));
        grid[y][width] = '\0';
    }

    // Each label is read once, from its first letter
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!isupper((unsigned char)grid[y][x])) continue;
            if (x + 1 < width && isupper((unsigned char)grid[y][x + 1])) {
                bool after = x + 2 < width && grid[y][x + 2] == '.';
                add_label(grid[y][x], grid[y][x + 1], y * width + (after ? x + 2 : x - 1));
            } else if (y + 1 < height && isupper((unsigned char)grid[y + 1][x])) {
                bool after = y + 2 < height && grid[y + 2][x] == '.';
                add_label(grid[y][x], grid[y + 1][x], (after ? y + 2 : y - 1) * width + x);
            }
        }
    }

    portal_targets = malloc(width * height * sizeof(int));
    portal_changes = malloc(width * height * sizeof(int));
    memset(portal_targets, -1, width * height * sizeof(int));
    for (int i = 0; i < label_count; i++) {
        if (labels[i].count != 2) continue;
        for (int side = 0; side < 2; side++) {
            int cell = labels[i].cells[side];
            portal_targets[cell] = labels[i].cells[1 - side];
            portal_changes[cell] = is_outer(cell) ? -1 : 1;
            portal_count++;
        }
    }

    int start = find_label("AA")->cells[0];
    int end = find_label("ZZ")->cells[0];

    int part_1_res = shortest_path(false, start, end);
    int part_2_res = shortest_path(true, start, end);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
