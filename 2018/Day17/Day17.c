#include <ctype.h>
#include <limits.h>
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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

// The water can go past the clay on the sides, and the spring can be outside of it
#define MARGIN 3

// '#' clay, '|' water passing through, '~' water at rest, 0 sand
static char *ground;
static int ground_width;
static int left_edge;

static char *cell(int x, int y) {
    return &ground[(size_t)y * ground_width + x - left_edge];
}

static bool solid(int x, int y) {
    return *cell(x, y) == '#' || *cell(x, y) == '~';
}

// Walk sideways on top of something solid.
// Returns the last x reached and fills whether a wall stopped the water
static int spread(int x, int y, int step, bool *wall) {
    while (true) {
        if (*cell(x + step, y) == '#') {
            *wall = true;
            return x;
        }
        x += step;
        if (!solid(x, y + 1)) {
            *wall = false;
            return x;
        }
    }
}

typedef struct {
    char axis;
    int first, low, high;
} Vein;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int num_veins;
    char **lines = split_lines(file_content, &num_veins);
    Vein *veins = malloc(num_veins * sizeof(Vein));
    int min_x = 500, max_x = 500, min_y = INT_MAX, max_y = INT_MIN;
    for (int i = 0; i < num_veins; i++) {
        Vein *vein = &veins[i];
        // e.g. "x=495, y=2..7"
        sscanf(lines[i], "%c=%d, %*c=%d..%d", &vein->axis, &vein->first, &vein->low, &vein->high);
        bool vertical = vein->axis == 'x';
        int vein_min_x = vertical ? vein->first : vein->low;
        int vein_max_x = vertical ? vein->first : vein->high;
        int vein_min_y = vertical ? vein->low : vein->first;
        int vein_max_y = vertical ? vein->high : vein->first;
        if (vein_min_x < min_x) min_x = vein_min_x;
        if (vein_max_x > max_x) max_x = vein_max_x;
        if (vein_min_y < min_y) min_y = vein_min_y;
        if (vein_max_y > max_y) max_y = vein_max_y;
    }

    left_edge = min_x - MARGIN;
    ground_width = max_x - min_x + 1 + 2 * MARGIN;
    ground = calloc((size_t)ground_width * (max_y + 2), sizeof(char));
    for (int i = 0; i < num_veins; i++) {
        for (int other = veins[i].low; other <= veins[i].high; other++) {
            if (veins[i].axis == 'x') *cell(veins[i].first, other) = '#';
            else *cell(other, veins[i].first) = '#';
        }
    }

    // Each source is a place where the water starts falling
    int capacity = 1024;
    int (*sources)[2] = malloc(capacity * sizeof(*sources));
    int num_sources = 0;
    sources[num_sources][0] = 500;
    sources[num_sources++][1] = 0;
    while (num_sources > 0) {
        num_sources--;
        int x = sources[num_sources][0];
        int y = sources[num_sources][1];

        // Fall until landing on something, or leaving the map
        while (y < max_y && !solid(x, y + 1) && *cell(x, y + 1) != '|') {
            y++;
            *cell(x, y) = '|';
        }
        if (y >= max_y || *cell(x, y + 1) == '|') continue;

        // Fill row by row until the water finds a way out
        int left, right;
        bool left_wall, right_wall;
        while (true) {
            left = spread(x, y, -1, &left_wall);
            right = spread(x, y, 1, &right_wall);
            char fill = left_wall && right_wall ? '~' : '|';
            for (int column = left; column <= right; column++) *cell(column, y) = fill;
            if (fill == '|') break;
            y--;
        }

        if (num_sources + 2 > capacity) {
            capacity *= 2;
            sources = realloc(sources, capacity * sizeof(*sources));
        }
        if (!left_wall) {
            sources[num_sources][0] = left;
            sources[num_sources++][1] = y;
        }
        if (!right_wall) {
            sources[num_sources][0] = right;
            sources[num_sources++][1] = y;
        }
    }

    for (int y = min_y; y <= max_y; y++) {
        for (int x = left_edge; x < left_edge + ground_width; x++) {
            part_1_res += *cell(x, y) == '|' || *cell(x, y) == '~';
            part_2_res += *cell(x, y) == '~';
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
