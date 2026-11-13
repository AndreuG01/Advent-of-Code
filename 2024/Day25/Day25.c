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

#define MAX_COLUMNS 8

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int (*locks)[MAX_COLUMNS] = malloc(sizeof(int[MAX_COLUMNS]) * num_lines);
    int (*keys)[MAX_COLUMNS] = malloc(sizeof(int[MAX_COLUMNS]) * num_lines);
    int num_locks = 0, num_keys = 0;
    int columns = strlen(file_content[0]);
    int space = 0;
    int start = 0;
    for (int line = 0; line <= num_lines; line++) {
        if (line < num_lines && file_content[line][0] != '\0') continue;
        // Height of each column, not counting the full row at the top (locks) or
        // at the bottom (keys)
        int *heights = file_content[start][0] == '#' ? locks[num_locks++] : keys[num_keys++];
        for (int col = 0; col < columns; col++) {
            heights[col] = -1;
            for (int row = start; row < line; row++) {
                if (file_content[row][col] == '#') heights[col]++;
            }
        }
        // The space a pin and a key can share is everything between the top and bottom rows
        space = line - start - 2;
        start = line + 1;
    }

    int part_1_res = 0;
    for (int lock = 0; lock < num_locks; lock++) {
        for (int key = 0; key < num_keys; key++) {
            bool fits = true;
            for (int col = 0; col < columns; col++) {
                if (locks[lock][col] + keys[key][col] > space) fits = false;
            }
            if (fits) part_1_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    return 0;
}
