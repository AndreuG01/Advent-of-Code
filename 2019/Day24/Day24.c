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

// 200 minutes can reach 200 levels up and down, and the neighbours one further
#define MIDDLE 202
#define LEVELS (2 * MIDDLE + 1)

typedef struct {
    int x;
    int y;
    int level;
} Cell;

typedef bool Bugs[LEVELS][5][5];
typedef int (*Neighbours)(int x, int y, int level, Cell *cells);

static int flat_neighbours(int x, int y, int level, Cell *cells) {
    const Cell next[4] = {{x + 1, y, level}, {x - 1, y, level}, {x, y + 1, level}, {x, y - 1, level}};
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (0 <= next[i].x && next[i].x < 5 && 0 <= next[i].y && next[i].y < 5) cells[count++] = next[i];
    }
    return count;
}

static int recursive_neighbours(int x, int y, int level, Cell *cells) {
    const int MOVES[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int count = 0;
    for (int move = 0; move < 4; move++) {
        int dx = MOVES[move][0];
        int dy = MOVES[move][1];
        int nx = x + dx;
        int ny = y + dy;
        if (nx < 0 || nx > 4 || ny < 0 || ny > 4) {
            // Out of this grid: the tile next to the centre, one level up
            cells[count++] = (Cell){2 + dx, 2 + dy, level - 1};
        } else if (nx == 2 && ny == 2) {
            // Into the centre: the whole facing edge, one level down
            for (int i = 0; i < 5; i++) {
                if (dx != 0) cells[count++] = (Cell){dx == 1 ? 0 : 4, i, level + 1};
                else cells[count++] = (Cell){i, dy == 1 ? 0 : 4, level + 1};
            }
        } else {
            cells[count++] = (Cell){nx, ny, level};
        }
    }
    return count;
}

static void step(Bugs bugs, Neighbours neighbours) {
    static int counts[LEVELS][5][5];
    memset(counts, 0, sizeof(counts));
    for (int level = 0; level < LEVELS; level++) {
        for (int y = 0; y < 5; y++) {
            for (int x = 0; x < 5; x++) {
                if (!bugs[level][y][x]) continue;
                Cell cells[16];
                int count = neighbours(x, y, level, cells);
                for (int i = 0; i < count; i++) counts[cells[i].level][cells[i].y][cells[i].x]++;
            }
        }
    }
    for (int level = 0; level < LEVELS; level++) {
        for (int y = 0; y < 5; y++) {
            for (int x = 0; x < 5; x++) {
                int count = counts[level][y][x];
                bugs[level][y][x] = count == 1 || (count == 2 && !bugs[level][y][x]);
            }
        }
    }
}

static int biodiversity(Bugs bugs) {
    int total = 0;
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            if (bugs[MIDDLE][y][x]) total += 1 << (y * 5 + x);
        }
    }
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    static Bugs start;
    static Bugs state;
    int x = 0, y = 0;
    for (char *cell = file_content; *cell != '\0'; cell++) {
        if (*cell == '\n') {
            x = 0;
            y++;
            continue;
        }
        start[MIDDLE][y][x] = *cell == '#';
        x++;
    }

    // Every biodiversity fits in 25 bits, so one flag per possible value is enough
    bool *seen = calloc(1 << 25, sizeof(bool));
    memcpy(state, start, sizeof(Bugs));
    while (!seen[biodiversity(state)]) {
        seen[biodiversity(state)] = true;
        step(state, flat_neighbours);
    }
    int part_1_res = biodiversity(state);

    memcpy(state, start, sizeof(Bugs));
    state[MIDDLE][2][2] = false;
    for (int i = 0; i < 200; i++) step(state, recursive_neighbours);
    int part_2_res = 0;
    for (int level = 0; level < LEVELS; level++) {
        for (int row = 0; row < 5; row++) {
            for (int column = 0; column < 5; column++) {
                if (state[level][row][column]) part_2_res++;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
