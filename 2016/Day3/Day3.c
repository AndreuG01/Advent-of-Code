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

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

static bool is_triangle(int a, int b, int c) {
    // The sum of the two smallest sides is the total without the biggest one
    int biggest = a > b ? a : b;
    if (c > biggest) biggest = c;
    return a + b + c - biggest > biggest;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_rows;
    char **lines = split_lines(file_content, &num_rows);

    int part_1_res = 0;
    int part_2_res = 0;

    int (*rows)[3] = malloc(num_rows * sizeof(int[3]));
    for (int i = 0; i < num_rows; i++) {
        sscanf(lines[i], "%d %d %d", &rows[i][0], &rows[i][1], &rows[i][2]);
        part_1_res += is_triangle(rows[i][0], rows[i][1], rows[i][2]);
    }

    // Part 2: every three rows hold three triangles, one per column
    for (int i = 0; i < num_rows - 2; i += 3) {
        for (int col = 0; col < 3; col++) {
            part_2_res += is_triangle(rows[i][col], rows[i + 1][col], rows[i + 2][col]);
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
