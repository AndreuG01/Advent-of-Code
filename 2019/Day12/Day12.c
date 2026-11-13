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

#define MAX_MOONS 16

static int moon_count = 0;
static int positions[MAX_MOONS][3];
static int velocities[MAX_MOONS][3];

static int64_t gcd(int64_t a, int64_t b) {
    while (b != 0) {
        int64_t rest = a % b;
        a = b;
        b = rest;
    }
    return a;
}

static void step_axis(int *position, int *velocity) {
    for (int i = 0; i < moon_count; i++) {
        for (int j = 0; j < moon_count; j++) {
            if (position[i] < position[j]) velocity[i]++;
            else if (position[i] > position[j]) velocity[i]--;
        }
    }
    for (int i = 0; i < moon_count; i++) position[i] += velocity[i];
}

static int64_t axis_period(int axis) {
    // Every step can be undone, so the first repeated state is the initial one
    int position[MAX_MOONS];
    int velocity[MAX_MOONS] = {0};
    for (int i = 0; i < moon_count; i++) position[i] = positions[i][axis];
    int64_t steps = 0;
    while (true) {
        step_axis(position, velocity);
        steps++;
        bool repeated = true;
        for (int i = 0; i < moon_count; i++) {
            if (position[i] != positions[i][axis] || velocity[i] != 0) repeated = false;
        }
        if (repeated) return steps;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int64_t part_1_res = 0;
    int64_t part_2_res = 1;

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        int *moon = positions[moon_count++];
        sscanf(line, "<x=%d, y=%d, z=%d>", &moon[0], &moon[1], &moon[2]);
    }

    // The axes don't depend on each other
    int moved[MAX_MOONS][3];
    for (int axis = 0; axis < 3; axis++) {
        int position[MAX_MOONS];
        int velocity[MAX_MOONS] = {0};
        for (int i = 0; i < moon_count; i++) position[i] = positions[i][axis];
        for (int i = 0; i < 1000; i++) step_axis(position, velocity);
        for (int i = 0; i < moon_count; i++) {
            moved[i][axis] = position[i];
            velocities[i][axis] = velocity[i];
        }
    }
    for (int i = 0; i < moon_count; i++) {
        int potential = abs(moved[i][0]) + abs(moved[i][1]) + abs(moved[i][2]);
        int kinetic = abs(velocities[i][0]) + abs(velocities[i][1]) + abs(velocities[i][2]);
        part_1_res += potential * kinetic;
    }

    for (int axis = 0; axis < 3; axis++) {
        int64_t period = axis_period(axis);
        part_2_res = part_2_res / gcd(part_2_res, period) * period;
    }

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
