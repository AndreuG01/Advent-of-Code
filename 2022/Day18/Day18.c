#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

// The droplet is small: the coordinates stay well inside this, moved by OFFSET to allow the air around it
#define SIZE 64
#define OFFSET 2

static bool cubes[SIZE][SIZE][SIZE];
static bool water[SIZE][SIZE][SIZE];

static const int MOVES[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    int lowest = SIZE, highest = 0;
    int (*list)[3] = malloc(count * sizeof(*list));
    for (int i = 0; i < count; i++) {
        int *cube = list[i];
        sscanf(lines[i], "%d,%d,%d", &cube[0], &cube[1], &cube[2]);
        for (int k = 0; k < 3; k++) {
            cube[k] += OFFSET;
            if (cube[k] - 1 < lowest) lowest = cube[k] - 1;
            if (cube[k] + 1 > highest) highest = cube[k] + 1;
        }
        cubes[cube[0]][cube[1]][cube[2]] = true;
    }

    int part_1_res = 0;
    for (int i = 0; i < count; i++) {
        for (int k = 0; k < 6; k++) {
            if (!cubes[list[i][0] + MOVES[k][0]][list[i][1] + MOVES[k][1]][list[i][2] + MOVES[k][2]]) part_1_res++;
        }
    }

    // Part 2: flood the air from outside the droplet, counting each time the water touches lava
    int part_2_res = 0;
    int (*pending)[3] = malloc(SIZE * SIZE * SIZE * sizeof(*pending));
    int head = 0, tail = 0;
    pending[tail][0] = pending[tail][1] = pending[tail][2] = lowest;
    tail++;
    water[lowest][lowest][lowest] = true;
    while (head < tail) {
        int *curr = pending[head++];
        for (int k = 0; k < 6; k++) {
            int x = curr[0] + MOVES[k][0];
            int y = curr[1] + MOVES[k][1];
            int z = curr[2] + MOVES[k][2];
            if (x < lowest || x > highest || y < lowest || y > highest || z < lowest || z > highest) continue;
            if (cubes[x][y][z]) {
                part_2_res++;
            } else if (!water[x][y][z]) {
                water[x][y][z] = true;
                pending[tail][0] = x;
                pending[tail][1] = y;
                pending[tail][2] = z;
                tail++;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
