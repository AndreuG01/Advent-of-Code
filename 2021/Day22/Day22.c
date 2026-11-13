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

// x1, x2, y1, y2, z1, z2, sign
typedef struct {
    long long values[7];
} Cuboid;

static long long biggest(long long first, long long second) {
    return first > second ? first : second;
}

static long long smallest(long long first, long long second) {
    return first < second ? first : second;
}

static int overlap(const Cuboid *cuboid, const Cuboid *other, Cuboid *common) {
    // The overlap with other, with the opposite sign of cuboid, if they touch
    for (int axis = 0; axis < 6; axis += 2) {
        common->values[axis] = biggest(cuboid->values[axis], other->values[axis]);
        common->values[axis + 1] = smallest(cuboid->values[axis + 1], other->values[axis + 1]);
        if (common->values[axis] > common->values[axis + 1]) return 0;
    }
    common->values[6] = -cuboid->values[6];
    return 1;
}

static long long volume(const Cuboid *cuboid) {
    const long long *v = cuboid->values;
    return v[6] * (v[1] - v[0] + 1) * (v[3] - v[2] + 1) * (v[5] - v[4] + 1);
}

static long long reboot(char **file_content, int num_lines, int only_small) {
    // Every step cancels what it overlaps by adding the overlap with the opposite sign.
    // The cubes that are on is then the sum of all the signed volumes.
    int capacity = 1024;
    int amount = 0;
    Cuboid *cuboids = malloc(capacity * sizeof(Cuboid));

    for (int i = 0; i < num_lines; i++) {
        Cuboid step = {.values = {[6] = 1}};
        long long *v = step.values;
        sscanf(file_content[i], "%*s x=%lld..%lld,y=%lld..%lld,z=%lld..%lld", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
        int small = 1;
        for (int axis = 0; axis < 6; axis++) small = small && v[axis] >= -50 && v[axis] <= 50;
        if (only_small && !small) continue;

        int previous_amount = amount;
        for (int j = 0; j < previous_amount + 1; j++) {
            if (amount + 1 >= capacity) {
                capacity *= 2;
                cuboids = realloc(cuboids, capacity * sizeof(Cuboid));
            }
            if (j == previous_amount) {
                if (strncmp(file_content[i], "on", 2) == 0) cuboids[amount++] = step;
            } else {
                Cuboid common;
                if (overlap(&cuboids[j], &step, &common)) cuboids[amount++] = common;
            }
        }
    }

    long long total = 0;
    for (int i = 0; i < amount; i++) total += volume(&cuboids[i]);
    free(cuboids);
    return total;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    long long part_1_res = reboot(file_content, num_lines, 1);
    long long part_2_res = reboot(file_content, num_lines, 0);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
