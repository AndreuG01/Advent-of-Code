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

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    // PART 1: X, Y, Z are rock, paper, scissors. PART 2: X -> lose, Y -> draw, Z -> win
    int scores_1[3][3] = {{4, 8, 3}, {1, 5, 9}, {7, 2, 6}};
    int scores_2[3][3] = {{3, 4, 8}, {1, 5, 9}, {2, 6, 7}};

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < count; i++) {
        int opponent = lines[i][0] - 'A';
        int mine = lines[i][2] - 'X';
        part_1_res += scores_1[opponent][mine];
        part_2_res += scores_2[opponent][mine];
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
