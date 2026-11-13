#include <stdint.h>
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

#define MAX_SCANNERS 64
#define MAX_BEACONS 64
#define PACK_OFFSET (1 << 19)

typedef struct {
    int position[3];
} Point;

typedef struct {
    Point beacons[MAX_BEACONS];
    int amount;
} Scanner;

static int rotations[24][6];

static void all_rotations(void) {
    // The 24 rotations: (axis for x, axis for y, axis for z, sign for x, sign for y, sign for z)
    static const int ORDERS[6][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {2, 1, 0}, {1, 0, 2}};
    static const int SIGNS[2] = {1, -1};
    int amount = 0;
    for (int i = 0; i < 6; i++) {
        int order_sign = i < 3 ? 1 : -1;  // the last 3 orders swap two axes, which mirrors the space
        for (int x = 0; x < 2; x++) {
            for (int y = 0; y < 2; y++) {
                for (int z = 0; z < 2; z++) {
                    if (order_sign * SIGNS[x] * SIGNS[y] * SIGNS[z] == 1) {  // skip the mirrored ones
                        int rotation[6] = {ORDERS[i][0], ORDERS[i][1], ORDERS[i][2], SIGNS[x], SIGNS[y], SIGNS[z]};
                        memcpy(rotations[amount++], rotation, sizeof(rotation));
                    }
                }
            }
        }
    }
}

static void rotate(const Scanner *scanner, const int *rotation, Scanner *rotated) {
    rotated->amount = scanner->amount;
    for (int i = 0; i < scanner->amount; i++) {
        for (int axis = 0; axis < 3; axis++) {
            rotated->beacons[i].position[axis] = scanner->beacons[i].position[rotation[axis]] * rotation[axis + 3];
        }
    }
}

// Three coordinates in one number, so a list of points can be sorted to count them
static uint64_t pack(int x, int y, int z) {
    return (uint64_t)(x + PACK_OFFSET) << 40 | (uint64_t)(y + PACK_OFFSET) << 20 | (uint64_t)(z + PACK_OFFSET);
}

static int compare_packed(const void *first, const void *second) {
    uint64_t a = *(const uint64_t *)first;
    uint64_t b = *(const uint64_t *)second;
    return (a > b) - (a < b);
}

static int find_offset(const Scanner *known, const Scanner *rotated, int *offset) {
    // If 12 beacons match, finds the position of the second scanner seen from the first one
    static uint64_t offsets[MAX_BEACONS * MAX_BEACONS];
    int amount = 0;
    for (int i = 0; i < known->amount; i++) {
        for (int j = 0; j < rotated->amount; j++) {
            const int *first = known->beacons[i].position;
            const int *second = rotated->beacons[j].position;
            offsets[amount++] = pack(first[0] - second[0], first[1] - second[1], first[2] - second[2]);
        }
    }
    qsort(offsets, amount, sizeof(uint64_t), compare_packed);

    int run = 0;
    for (int i = 0; i < amount; i++) {
        run = i > 0 && offsets[i] == offsets[i - 1] ? run + 1 : 1;
        if (run >= 12) {
            offset[0] = (int)(offsets[i] >> 40) - PACK_OFFSET;
            offset[1] = (int)(offsets[i] >> 20 & 0xFFFFF) - PACK_OFFSET;
            offset[2] = (int)(offsets[i] & 0xFFFFF) - PACK_OFFSET;
            return 1;
        }
    }
    return 0;
}

static Scanner scanners[MAX_SCANNERS];
static Scanner aligned[MAX_SCANNERS];
static int positions[MAX_SCANNERS][3];

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int num_scanners = 0;
    for (int i = 0; i < num_lines; i++) {
        if (strncmp(file_content[i], "---", 3) == 0) {
            num_scanners++;
        } else if (file_content[i][0] != '\0') {
            Scanner *scanner = &scanners[num_scanners - 1];
            int *position = scanner->beacons[scanner->amount++].position;
            sscanf(file_content[i], "%d,%d,%d", &position[0], &position[1], &position[2]);
        }
    }
    all_rotations();

    // Put every scanner in the coordinates of scanner 0
    aligned[0] = scanners[0];
    int num_aligned = 1;
    int pending[MAX_SCANNERS];
    int num_pending = num_scanners - 1;
    for (int i = 0; i < num_pending; i++) pending[i] = i + 1;

    for (int current = 0; current < num_aligned; current++) {
        int remaining = 0;
        for (int i = 0; i < num_pending; i++) {
            int found = 0;
            for (int rotation = 0; rotation < 24 && !found; rotation++) {
                Scanner rotated;
                int offset[3];
                rotate(&scanners[pending[i]], rotations[rotation], &rotated);
                if (find_offset(&aligned[current], &rotated, offset)) {
                    for (int j = 0; j < rotated.amount; j++) {
                        for (int axis = 0; axis < 3; axis++) rotated.beacons[j].position[axis] += offset[axis];
                    }
                    aligned[num_aligned] = rotated;
                    memcpy(positions[num_aligned], offset, sizeof(offset));
                    num_aligned++;
                    found = 1;
                }
            }
            if (!found) pending[remaining++] = pending[i];
        }
        num_pending = remaining;
    }

    static uint64_t beacons[MAX_SCANNERS * MAX_BEACONS];
    int amount = 0;
    for (int i = 0; i < num_aligned; i++) {
        for (int j = 0; j < aligned[i].amount; j++) {
            const int *position = aligned[i].beacons[j].position;
            beacons[amount++] = pack(position[0], position[1], position[2]);
        }
    }
    qsort(beacons, amount, sizeof(uint64_t), compare_packed);

    int part_1_res = 0;
    for (int i = 0; i < amount; i++) {
        if (i == 0 || beacons[i] != beacons[i - 1]) part_1_res++;
    }

    int part_2_res = 0;
    for (int i = 0; i < num_aligned; i++) {
        for (int j = 0; j < num_aligned; j++) {
            int distance = 0;
            for (int axis = 0; axis < 3; axis++) distance += abs(positions[i][axis] - positions[j][axis]);
            if (distance > part_2_res) part_2_res = distance;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
