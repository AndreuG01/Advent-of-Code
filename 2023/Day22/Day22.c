#include <ctype.h>
#include <stdbool.h>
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
    int x1, y1, z1, x2, y2, z2;
    int position; // Order in the file, so ties stay in the same order
} Brick;

typedef struct {
    int *items;
    int length, capacity;
} IntList;

static void push(IntList *list, int value) {
    if (list->length == list->capacity) {
        list->capacity = list->capacity ? list->capacity * 2 : 4;
        list->items = realloc(list->items, list->capacity * sizeof(int));
    }
    list->items[list->length++] = value;
}

static bool contains(const IntList *list, int value) {
    for (int i = 0; i < list->length; i++) {
        if (list->items[i] == value) return true;
    }
    return false;
}

static int min(int a, int b) {
    return a < b ? a : b;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

static int compare_bricks(const void *first, const void *second) {
    const Brick *a = first;
    const Brick *b = second;
    int low_a = min(a->z1, a->z2);
    int low_b = min(b->z1, b->z2);
    return low_a != low_b ? low_a - low_b : a->position - b->position;
}

int main(int argc, char **argv) {
    int num_bricks;
    char **lines = split_lines(read_file(argv[1]), &num_bricks);

    Brick *bricks = malloc(num_bricks * sizeof(Brick));
    int width = 0;
    int depth = 0;
    for (int i = 0; i < num_bricks; i++) {
        Brick *brick = &bricks[i];
        sscanf(lines[i], "%d,%d,%d~%d,%d,%d", &brick->x1, &brick->y1, &brick->z1, &brick->x2, &brick->y2, &brick->z2);
        brick->position = i;
        width = max(width, max(brick->x1, brick->x2) + 1);
        depth = max(depth, max(brick->y1, brick->y2) + 1);
    }

    // Lowest bricks first, so each one falls onto bricks that have already settled
    qsort(bricks, num_bricks, sizeof(Brick), compare_bricks);

    // For each (x, y): height of the highest cube and brick it belongs to (-1 if none)
    int *heights = calloc(width * depth, sizeof(int));
    int *top_brick = malloc(width * depth * sizeof(int));
    for (int i = 0; i < width * depth; i++) top_brick[i] = -1;

    IntList *supported_by = calloc(num_bricks, sizeof(IntList)); // supported_by[i] = bricks that hold brick i
    IntList *supports = calloc(num_bricks, sizeof(IntList)); // supports[i] = bricks that brick i holds

    for (int i = 0; i < num_bricks; i++) {
        Brick *brick = &bricks[i];
        int low_x = min(brick->x1, brick->x2), high_x = max(brick->x1, brick->x2);
        int low_y = min(brick->y1, brick->y2), high_y = max(brick->y1, brick->y2);

        int floor = 0;
        for (int x = low_x; x <= high_x; x++) {
            for (int y = low_y; y <= high_y; y++) floor = max(floor, heights[x * depth + y]);
        }

        for (int x = low_x; x <= high_x; x++) {
            for (int y = low_y; y <= high_y; y++) {
                int below = top_brick[x * depth + y];
                if (below >= 0 && heights[x * depth + y] == floor && !contains(&supported_by[i], below)) {
                    push(&supported_by[i], below);
                    push(&supports[below], i);
                }
            }
        }

        int top = floor + abs(brick->z2 - brick->z1) + 1;
        for (int x = low_x; x <= high_x; x++) {
            for (int y = low_y; y <= high_y; y++) {
                heights[x * depth + y] = top;
                top_brick[x * depth + y] = i;
            }
        }
    }

    // A brick is safe if everything it holds has another support
    int part_1_res = 0;
    for (int i = 0; i < num_bricks; i++) {
        bool safe = true;
        for (int j = 0; j < supports[i].length; j++) {
            safe = safe && supported_by[supports[i].items[j]].length > 1;
        }
        part_1_res += safe;
    }

    // Part 2: bricks are in falling order, so one pass finds everything that falls
    int part_2_res = 0;
    bool *fallen = malloc(num_bricks * sizeof(bool));
    for (int i = 0; i < num_bricks; i++) {
        memset(fallen, 0, num_bricks * sizeof(bool));
        fallen[i] = true;
        for (int j = i + 1; j < num_bricks; j++) {
            bool falls = supported_by[j].length > 0;
            for (int k = 0; k < supported_by[j].length; k++) {
                falls = falls && fallen[supported_by[j].items[k]];
            }
            if (falls) {
                fallen[j] = true;
                part_2_res++;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
