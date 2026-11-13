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

static bool seen[2021];

static bool is_seen(int entry) {
    return 0 <= entry && entry <= 2020 && seen[entry];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int count;
    char **lines = split_lines(file_content, &count);
    int *entries = malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        entries[i] = atoi(lines[i]);
        if (0 <= entries[i] && entries[i] <= 2020) seen[entries[i]] = true;
    }

    // For each entry, the one that completes 2020 is known: just check if it exists
    for (int i = 0; i < count; i++) {
        int a = entries[i];
        if (is_seen(2020 - a)) part_1_res = (long long) a * (2020 - a);
        for (int j = i + 1; j < count; j++) {
            int b = entries[j];
            if (is_seen(2020 - a - b)) part_2_res = (long long) a * b * (2020 - a - b);
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
