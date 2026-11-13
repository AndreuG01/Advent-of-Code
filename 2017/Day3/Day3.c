#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// The sums grow so fast that the spiral passes any target long before this size
#define GRID 201
#define MIDDLE (GRID / 2)

static long long values[GRID][GRID];

int main(int argc, char **argv) {
    long long target = atoll(read_input(argv[1]));

    long long part_1_res = 0;
    long long part_2_res = 0;

    // Square n is the last one of ring r when n = (2r + 1)^2
    long long ring = 0;
    while ((2 * ring + 1) * (2 * ring + 1) < target) ring++;

    if (ring > 0) {
        // Within a ring, the distance to the middle of a side repeats every 2r squares
        long long side = 2 * ring;
        long long offset = (target - (2 * ring - 1) * (2 * ring - 1) - ring) % side;
        if (offset < 0) offset += side;
        part_1_res = ring + (offset < side - offset ? offset : side - offset);
    }

    // Walk the spiral: the side length grows by one every two turns
    values[MIDDLE][MIDDLE] = 1;
    int x = MIDDLE, y = MIDDLE;
    int dx = 1, dy = 0;
    int side = 1;
    while (part_2_res <= target) {
        for (int turn = 0; turn < 2; turn++) {
            for (int step = 0; step < side; step++) {
                x += dx;
                y += dy;
                long long total = 0;
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) total += values[x + i][y + j];
                }
                values[x][y] = total;
                if (total > target && part_2_res <= target) part_2_res = total;
            }
            int old_dx = dx;
            dx = -dy;
            dy = old_dx;
        }
        side++;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
