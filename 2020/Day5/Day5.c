#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

static int seat_id(const char *boarding_pass) {
    // Each letter halves the range, so the pass is just a binary number
    // and row * 8 + column is that same number
    int res = 0;
    for (const char *c = boarding_pass; *c; c++) {
        res = res * 2 + (*c == 'B' || *c == 'R' ? 1 : 0);
    }
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_2_res = 0;

    static bool seats[1025];
    int lowest = 1024;
    int highest = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    for (int i = 0; i < num_lines; i++) {
        int seat = seat_id(lines[i]);
        seats[seat] = true;
        if (seat < lowest) lowest = seat;
        if (seat > highest) highest = seat;
    }

    int part_1_res = highest;

    for (int seat = lowest; seat < highest; seat++) {
        if (!seats[seat] && seats[seat - 1] && seats[seat + 1]) part_2_res = seat;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
