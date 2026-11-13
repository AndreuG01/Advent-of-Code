#include <ctype.h>
#include <stdbool.h>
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

static char *stack;

// The units of the letter "removed" are left out; 0 removes nothing
static int react(const char *polymer, char removed) {
    // Same letter, opposite case: their codes differ by exactly 32
    int size = 0;
    for (const char *unit = polymer; *unit; unit++) {
        if (tolower((unsigned char)*unit) == removed) continue;
        if (size > 0 && abs(stack[size - 1] - *unit) == 32) size--;
        else stack[size++] = *unit;
    }
    return size;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    stack = malloc(strlen(file_content) + 1);

    int part_1_res = react(file_content, 0);
    int part_2_res = strlen(file_content);

    bool present[256] = {false};
    for (char *unit = file_content; *unit; unit++) present[tolower((unsigned char)*unit)] = true;

    for (int letter = 0; letter < 256; letter++) {
        if (!present[letter]) continue;
        int length = react(file_content, letter);
        if (length < part_2_res) part_2_res = length;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
