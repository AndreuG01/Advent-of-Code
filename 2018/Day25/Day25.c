#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

typedef struct {
    int values[4];
} Point;

static int distance(const Point *a, const Point *b) {
    int res = 0;
    for (int i = 0; i < 4; i++) res += abs(a->values[i] - b->values[i]);
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int num_points;
    char **lines = split_lines(file_content, &num_points);
    Point *points = malloc(num_points * sizeof(Point));
    for (int i = 0; i < num_points; i++) {
        int *v = points[i].values;
        sscanf(lines[i], "%d,%d,%d,%d", &v[0], &v[1], &v[2], &v[3]);
    }

    // Flood fill: every point reached from a new one is in its constellation
    bool *visited = calloc(num_points, sizeof(bool));
    int *pending = malloc(num_points * sizeof(int));
    for (int start = 0; start < num_points; start++) {
        if (visited[start]) continue;
        part_1_res++;
        visited[start] = true;
        int num_pending = 0;
        pending[num_pending++] = start;
        while (num_pending > 0) {
            int curr = pending[--num_pending];
            for (int other = 0; other < num_points; other++) {
                if (!visited[other] && distance(&points[curr], &points[other]) <= 3) {
                    visited[other] = true;
                    pending[num_pending++] = other;
                }
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
