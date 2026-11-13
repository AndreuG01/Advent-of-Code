#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIDE 512
#define CENTRE (SIDE / 2)
#define DAYS 100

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

// Hexagons fit in a normal grid if ne and sw are diagonals of it:
// e, w, ne, nw, se and sw
static const int DIRECTIONS[6][2] = {{1, 0}, {-1, 0}, {1, -1}, {0, -1}, {0, 1}, {-1, 1}};

// C has no sets, but the tiles only spread one step a day,
// so a plain array holds all the floor they can reach
static bool black[SIDE][SIDE];
static int counts[SIDE][SIDE];

static void find_tile(const char *line, int *x, int *y) {
    *x = CENTRE;
    *y = CENTRE;
    int i = 0;
    while (line[i]) {
        // n and s always go with the next letter
        int direction;
        if (line[i] == 'e') direction = 0;
        else if (line[i] == 'w') direction = 1;
        else if (line[i] == 'n') direction = line[i + 1] == 'e' ? 2 : 3;
        else direction = line[i + 1] == 'e' ? 4 : 5;
        *x += DIRECTIONS[direction][0];
        *y += DIRECTIONS[direction][1];
        i += line[i] == 'n' || line[i] == 's' ? 2 : 1;
    }
}

static int count_black(void) {
    int res = 0;
    for (int x = 0; x < SIDE; x++) {
        for (int y = 0; y < SIDE; y++) {
            if (black[x][y]) res++;
        }
    }
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    for (int i = 0; i < num_lines; i++) {
        int x, y;
        find_tile(lines[i], &x, &y);
        black[x][y] = !black[x][y];  // flips the tile
    }

    int part_1_res = count_black();

    // Part 2: each black tile adds 1 to its neighbours
    for (int day = 0; day < DAYS; day++) {
        memset(counts, 0, sizeof(counts));
        for (int x = 1; x < SIDE - 1; x++) {
            for (int y = 1; y < SIDE - 1; y++) {
                if (!black[x][y]) continue;
                for (int i = 0; i < 6; i++) {
                    counts[x + DIRECTIONS[i][0]][y + DIRECTIONS[i][1]]++;
                }
            }
        }
        for (int x = 0; x < SIDE; x++) {
            for (int y = 0; y < SIDE; y++) {
                black[x][y] = counts[x][y] == 2 || (counts[x][y] == 1 && black[x][y]);
            }
        }
    }

    int part_2_res = count_black();

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
