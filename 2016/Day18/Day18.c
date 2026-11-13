#include <ctype.h>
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
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

static int safe_tiles(const char *first_row, int num_rows) {
    // All four rules of the puzzle say the same: a tile is a trap when its left
    // and right tiles differ. One extra safe tile on each side covers the walls
    int width = strlen(first_row);
    bool *row = calloc(width + 2, sizeof(bool));
    bool *next = calloc(width + 2, sizeof(bool));
    for (int i = 0; i < width; i++) row[i + 1] = first_row[i] == '^';

    int safe = 0;
    for (int i = 0; i < num_rows; i++) {
        for (int col = 1; col <= width; col++) {
            safe += !row[col];
            next[col] = row[col - 1] != row[col + 1];
        }
        bool *swap = row;
        row = next;
        next = swap;
    }
    free(row);
    free(next);
    return safe;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    // The example has fewer rows
    int part_1_res = safe_tiles(file_content, strstr(argv[1], "example") != NULL ? 10 : 40);
    int part_2_res = safe_tiles(file_content, 400000);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
