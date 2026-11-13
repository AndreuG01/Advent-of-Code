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

static char **content;
static int rows, cols;

// Whether walking from (i, j) in the direction (di, dj) reads the word
static bool word_at(int i, int j, int di, int dj, const char *word) {
    for (int tmp = 0; word[tmp]; tmp++) {
        int x = i + di * tmp, y = j + dj * tmp;
        if (x < 0 || y < 0 || x >= rows || y >= cols || content[x][y] != word[tmp]) return false;
    }
    return true;
}

static int part_1(void) {
    int directions[8][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    int res = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            for (int d = 0; d < 8; d++) {
                if (word_at(i, j, directions[d][0], directions[d][1], "XMAS")) res++;
            }
        }
    }
    return res;
}

static int part_2(void) {
    int res = 0;
    for (int i = 1; i + 1 < rows; i++) {
        for (int j = 1; j + 1 < cols; j++) {
            // Both diagonals through the middle A have to read MAS or SAM
            bool first = word_at(i - 1, j - 1, 1, 1, "MAS") || word_at(i - 1, j - 1, 1, 1, "SAM");
            bool second = word_at(i - 1, j + 1, 1, -1, "MAS") || word_at(i - 1, j + 1, 1, -1, "SAM");
            if (first && second) res++;
        }
    }
    return res;
}

int main(int argc, char **argv) {
    content = read_lines(argv[1], &rows);
    cols = strlen(content[0]);

    printf("Part 1 res: %d\n", part_1());
    printf("Part 2 res: %d\n", part_2());
    return 0;
}
