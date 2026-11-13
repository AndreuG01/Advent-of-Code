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

static long long snafu_to_decimal(const char *snafu) {
    long long number = 0;
    for (const char *c = snafu; *c; c++) {
        int digit = *c - '0';
        if (*c == '=') digit = -2;
        if (*c == '-') digit = -1;
        number = number * 5 + digit;
    }
    return number;
}

static void decimal_to_snafu(long long number, char *snafu) {
    char reversed[64];
    int length = 0;
    while (number > 0) {
        // The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
        int digit = (number + 2) % 5 - 2;
        reversed[length++] = "=-012"[digit + 2];
        number = (number + 2) / 5;
    }
    for (int i = 0; i < length; i++) snafu[i] = reversed[length - 1 - i];
    snafu[length] = '\0';
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    long long total = 0;
    for (int i = 0; i < count; i++) total += snafu_to_decimal(lines[i]);

    char part_1_res[64];
    decimal_to_snafu(total, part_1_res);
    int part_2_res = 0;  // Day 25 has no puzzle for part 2

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
