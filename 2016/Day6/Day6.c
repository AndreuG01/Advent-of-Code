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

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int width = strlen(lines[0]);
    char *part_1_res = calloc(width + 1, 1);
    char *part_2_res = calloc(width + 1, 1);

    for (int col = 0; col < width; col++) {
        int counts[256] = {0};
        unsigned char letters[256];  // in order of appearance, for ties
        int num_letters = 0;
        for (int i = 0; i < num_lines; i++) {
            unsigned char letter = lines[i][col];
            if (counts[letter]++ == 0) letters[num_letters++] = letter;
        }

        unsigned char most = letters[0], least = letters[0];
        for (int i = 0; i < num_letters; i++) {
            if (counts[letters[i]] > counts[most]) most = letters[i];
            if (counts[letters[i]] <= counts[least]) least = letters[i];
        }
        part_1_res[col] = most;
        part_2_res[col] = least;
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
