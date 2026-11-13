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

static int target[4];

static int launch(int velocity_x, int velocity_y) {
    // Returns the highest y reached, or -1 if the probe never stops inside the target
    int x = 0;
    int y = 0;
    int highest = 0;
    while (x <= target[1] && y >= target[2]) {
        x += velocity_x;
        y += velocity_y;
        if (y > highest) highest = y;
        if (target[0] <= x && x <= target[1] && target[2] <= y && y <= target[3]) return highest;
        if (velocity_x > 0) velocity_x--;
        velocity_y--;
    }
    return -1;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // "target area: x=20..30, y=-10..-5"
    sscanf(file_content[0], "target area: x=%d..%d, y=%d..%d", &target[0], &target[1], &target[2], &target[3]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int velocity_x = 1; velocity_x <= target[1]; velocity_x++) {
        // Going up, the probe comes back to y = 0 with the same speed, so a bigger velocity_y overshoots
        for (int velocity_y = target[2]; velocity_y <= -target[2]; velocity_y++) {
            int highest = launch(velocity_x, velocity_y);
            if (highest != -1) {
                if (highest > part_1_res) part_1_res = highest;
                part_2_res++;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
