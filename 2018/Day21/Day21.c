#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

static long long seed, multiplier;

static long long next_value(long long value) {
    long long bits = value | 65536;
    value = seed;
    while (true) {
        value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215;
        if (bits < 256) return value;
        bits /= 256;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_2_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    // The program only stops when a generated number equals register 0, so the
    // program is this same loop written directly, reading its two constants from
    // the input (the first line is the #ip one)
    sscanf(lines[8], "%*s %lld", &seed);
    sscanf(lines[12], "%*s %*s %lld", &multiplier);

    // Part 1: the first number generated stops the program soonest.
    // Part 2: the numbers end up repeating, so the last new one takes the longest
    bool *seen = calloc(16777216, sizeof(bool));  // the numbers have 24 bits
    long long value = next_value(0);
    long long part_1_res = value;
    while (!seen[value]) {
        seen[value] = true;
        part_2_res = value;
        value = next_value(value);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
