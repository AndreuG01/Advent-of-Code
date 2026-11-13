#include <ctype.h>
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

#define SIZE 300

static int serial;

// sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
// total of any square takes four lookups
static int sums[SIZE + 1][SIZE + 1];

static int power_level(int x, int y) {
    int rack_id = x + 10;
    int power = (rack_id * y + serial) * rack_id;
    return (power / 100) % 10 - 5;
}

static int best_square(int square, int *best_x, int *best_y) {
    int best_total = -1000000000;
    for (int y = 1; y <= SIZE - square + 1; y++) {
        for (int x = 1; x <= SIZE - square + 1; x++) {
            int total = sums[y + square - 1][x + square - 1] - sums[y - 1][x + square - 1]
                      - sums[y + square - 1][x - 1] + sums[y - 1][x - 1];
            if (total > best_total) {
                best_total = total;
                *best_x = x;
                *best_y = y;
            }
        }
    }
    return best_total;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char part_1_res[32];
    char part_2_res[32];

    serial = atoi(file_content);

    for (int y = 1; y <= SIZE; y++) {
        for (int x = 1; x <= SIZE; x++) {
            sums[y][x] = power_level(x, y) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1];
        }
    }

    int x, y;
    best_square(3, &x, &y);
    snprintf(part_1_res, sizeof(part_1_res), "%d,%d", x, y);

    int best_total = -1000000000;
    for (int square = 1; square <= SIZE; square++) {
        int total = best_square(square, &x, &y);
        if (total > best_total) {
            best_total = total;
            snprintf(part_2_res, sizeof(part_2_res), "%d,%d,%d", x, y, square);
        }
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
