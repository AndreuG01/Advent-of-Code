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

#define MAX_ANTENNAS 64

static int max_x, max_y;
static bool *antinodes_1, *antinodes_2;

static void mark(bool *antinodes, int x, int y) {
    if (x >= 0 && x <= max_x && y >= 0 && y <= max_y) antinodes[x * (max_y + 1) + y] = true;
}

static int count_marks(const bool *antinodes) {
    int count = 0;
    for (int i = 0; i < (max_x + 1) * (max_y + 1); i++) {
        if (antinodes[i]) count++;
    }
    return count;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    static int antennas[128][MAX_ANTENNAS][2];
    static int num_antennas[128];
    max_x = num_lines - 1;
    max_y = strlen(file_content[0]) - 1;
    for (int x = 0; x <= max_x; x++) {
        for (int y = 0; y <= max_y; y++) {
            int character = file_content[x][y];
            if (character != '.') {
                antennas[character][num_antennas[character]][0] = x;
                antennas[character][num_antennas[character]][1] = y;
                num_antennas[character]++;
            }
        }
    }

    int num_generate = num_lines;
    antinodes_1 = calloc((max_x + 1) * (max_y + 1), sizeof(bool));
    antinodes_2 = calloc((max_x + 1) * (max_y + 1), sizeof(bool));
    for (int character = 0; character < 128; character++) {
        for (int i = 0; i < num_antennas[character]; i++) {
            for (int j = i + 1; j < num_antennas[character]; j++) {
                int x1 = antennas[character][i][0], y1 = antennas[character][i][1];
                int x2 = antennas[character][j][0], y2 = antennas[character][j][1];
                int offset_x = x2 - x1, offset_y = y2 - y1;

                mark(antinodes_1, x1 - offset_x, y1 - offset_y);
                mark(antinodes_1, x2 + offset_x, y2 + offset_y);

                for (int t = 0; t < num_generate; t++) {
                    mark(antinodes_2, x1 - offset_x * t, y1 - offset_y * t);
                    mark(antinodes_2, x2 + offset_x * t, y2 + offset_y * t);
                }
            }
        }
    }

    printf("Part 1 res: %d\n", count_marks(antinodes_1));
    printf("Part 2 res: %d\n", count_marks(antinodes_2));
    return 0;
}
