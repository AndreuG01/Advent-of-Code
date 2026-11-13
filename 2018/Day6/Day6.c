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

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int num_coordinates;
    char **lines = split_lines(file_content, &num_coordinates);
    int *xs = malloc(num_coordinates * sizeof(int));
    int *ys = malloc(num_coordinates * sizeof(int));
    int min_x = INT_MAX, max_x = INT_MIN, min_y = INT_MAX, max_y = INT_MIN;
    for (int i = 0; i < num_coordinates; i++) {
        sscanf(lines[i], "%d, %d", &xs[i], &ys[i]);
        if (xs[i] < min_x) min_x = xs[i];
        if (xs[i] > max_x) max_x = xs[i];
        if (ys[i] < min_y) min_y = ys[i];
        if (ys[i] > max_y) max_y = ys[i];
    }

    // The example uses a smaller limit than the real input
    int max_total = strstr(argv[1], "example") ? 32 : 10000;

    int *areas = calloc(num_coordinates, sizeof(int));
    bool *infinite = calloc(num_coordinates, sizeof(bool));
    for (int x = min_x; x <= max_x; x++) {
        for (int y = min_y; y <= max_y; y++) {
            int closest = INT_MAX;
            int owner = -1;
            int total_distance = 0;
            for (int i = 0; i < num_coordinates; i++) {
                int distance = abs(x - xs[i]) + abs(y - ys[i]);
                total_distance += distance;
                if (distance < closest) {
                    closest = distance;
                    owner = i;
                } else if (distance == closest) {
                    owner = -1;
                }
            }

            if (total_distance < max_total) part_2_res++;

            if (owner >= 0) {
                areas[owner]++;
                // An area that reaches the border keeps growing outside of it
                if (x == min_x || x == max_x || y == min_y || y == max_y) infinite[owner] = true;
            }
        }
    }

    for (int i = 0; i < num_coordinates; i++) {
        if (!infinite[i] && areas[i] > part_1_res) part_1_res = areas[i];
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
