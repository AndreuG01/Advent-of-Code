#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

static int rows, cols;
static int *distance_to;  // -1 for walls
static int *track;        // The cells in the order of the race
static int track_size;

// How many cheats of at most max_cheat moves save at least 100 picoseconds
static int cheat_savings(int max_cheat) {
    int res = 0;
    // A cheat goes in a straight line through walls from one track tile to
    // another one at most max_cheat moves away (Manhattan distance). It saves
    // the part of the track it skips minus the moves the cheat itself takes.
    for (int i = 0; i < track_size; i++) {
        int x = track[i] / cols, y = track[i] % cols;
        for (int dx = -max_cheat; dx <= max_cheat; dx++) {
            int rest = max_cheat - abs(dx);
            for (int dy = -rest; dy <= rest; dy++) {
                int tx = x + dx, ty = y + dy;
                if (tx < 0 || tx >= rows || ty < 0 || ty >= cols || distance_to[tx * cols + ty] < 0) continue;
                if (distance_to[tx * cols + ty] - distance_to[x * cols + y] - abs(dx) - abs(dy) >= 100) res++;
            }
        }
    }
    return res;
}

int main(int argc, char **argv) {
    char **file_content = read_lines(argv[1], &rows);
    cols = strlen(file_content[0]);

    int x = 0, y = 0, end_x = 0, end_y = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (file_content[i][j] == 'S') {
                x = i;
                y = j;
            } else if (file_content[i][j] == 'E') {
                end_x = i;
                end_y = j;
            }
        }
    }

    // There is a single path from S to E, so walk it and store how many
    // picoseconds it takes to reach every tile of the track
    distance_to = malloc(sizeof(int) * rows * cols);
    track = malloc(sizeof(int) * rows * cols);
    for (int i = 0; i < rows * cols; i++) distance_to[i] = -1;
    distance_to[x * cols + y] = 0;
    track[track_size++] = x * cols + y;
    int offsets[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (x != end_x || y != end_y) {
        for (int o = 0; o < 4; o++) {
            int nx = x + offsets[o][0], ny = y + offsets[o][1];
            if (file_content[nx][ny] != '#' && distance_to[nx * cols + ny] < 0) {
                distance_to[nx * cols + ny] = track_size;
                track[track_size++] = nx * cols + ny;
                x = nx;
                y = ny;
                break;
            }
        }
    }

    printf("Part 1 res: %d\n", cheat_savings(2));
    // Part 2: cheats can now last up to 20 picoseconds
    printf("Part 2 res: %d\n", cheat_savings(20));
    return 0;
}
