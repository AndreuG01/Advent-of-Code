#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The whole file, without the whitespace at the end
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
    fclose(file);
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// Sets how the action moves, if it is one of N, S, E and W
static bool move_of(char action, int *d_x, int *d_y) {
    *d_x = action == 'E' ? 1 : action == 'W' ? -1 : 0;
    *d_y = action == 'N' ? 1 : action == 'S' ? -1 : 0;
    return *d_x != 0 || *d_y != 0;
}

static void turn_right(int *x, int *y, int degrees) {
    for (int i = 0; i < degrees / 90; i++) {
        int old_x = *x;
        *x = *y;
        *y = -old_x;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int count;
    char **lines = split_lines(file_content, &count);

    // Part 1: (d_x, d_y) is the direction the ship is facing
    int x = 0, y = 0;
    int d_x = 1, d_y = 0;
    for (int i = 0; i < count; i++) {
        char action = lines[i][0];
        int value = atoi(lines[i] + 1);
        int move_x, move_y;
        if (move_of(action, &move_x, &move_y)) {
            x += move_x * value;
            y += move_y * value;
        } else if (action == 'F') {
            x += d_x * value;
            y += d_y * value;
        } else {
            turn_right(&d_x, &d_y, action == 'R' ? value : 360 - value);
        }
    }
    int part_1_res = abs(x) + abs(y);

    // Part 2: the same, but N, S, E and W move the waypoint (w_x, w_y)
    x = 0;
    y = 0;
    int w_x = 10, w_y = 1;
    for (int i = 0; i < count; i++) {
        char action = lines[i][0];
        int value = atoi(lines[i] + 1);
        int move_x, move_y;
        if (move_of(action, &move_x, &move_y)) {
            w_x += move_x * value;
            w_y += move_y * value;
        } else if (action == 'F') {
            x += w_x * value;
            y += w_y * value;
        } else {
            turn_right(&w_x, &w_y, action == 'R' ? value : 360 - value);
        }
    }
    int part_2_res = abs(x) + abs(y);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
