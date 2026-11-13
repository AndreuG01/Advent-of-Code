#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define MODULUS 20201227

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

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int count;
    char **lines = split_lines(file_content, &count);
    long long card_key = atoll(lines[0]);
    long long door_key = atoll(lines[1]);

    // The card's loop size is how many times 7 has to be transformed to get its key.
    // The door's key is transformed the same number of times along the way
    long long part_1_res = 1;
    int part_2_res = 0;
    long long value = 1;
    while (value != card_key) {
        value = value * 7 % MODULUS;
        part_1_res = part_1_res * door_key % MODULUS;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
