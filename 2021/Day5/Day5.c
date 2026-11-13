#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

static int sign(int value) {
    return (value > 0) - (value < 0);
}

static int count_overlaps(char **file_content, int num_lines, int diagonals) {
    // The points are kept in a grid as big as the biggest coordinate
    int size = 0;
    for (int i = 0; i < num_lines; i++) {
        int x1, y1, x2, y2;
        sscanf(file_content[i], "%d,%d -> %d,%d", &x1, &y1, &x2, &y2);
        int biggest = x1 > y1 ? x1 : y1;
        if (x2 > biggest) biggest = x2;
        if (y2 > biggest) biggest = y2;
        if (biggest + 1 > size) size = biggest + 1;
    }
    int *all_points_counter = calloc((size_t)size * size, sizeof(int));

    for (int i = 0; i < num_lines; i++) {
        int x1, y1, x2, y2;
        sscanf(file_content[i], "%d,%d -> %d,%d", &x1, &y1, &x2, &y2);

        if (x1 != x2 && y1 != y2 && !diagonals) continue;

        // Each step moves x and y by -1, 0 or 1
        int step_x = sign(x2 - x1);
        int step_y = sign(y2 - y1);
        int steps = abs(x2 - x1) > abs(y2 - y1) ? abs(x2 - x1) : abs(y2 - y1);
        for (int j = 0; j <= steps; j++) {
            all_points_counter[(y1 + j * step_y) * size + x1 + j * step_x]++;
        }
    }

    int overlaps = 0;
    for (int i = 0; i < size * size; i++) {
        if (all_points_counter[i] > 1) overlaps++;
    }
    free(all_points_counter);
    return overlaps;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int part_1_res = count_overlaps(file_content, num_lines, 0);
    int part_2_res = count_overlaps(file_content, num_lines, 1);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
