#include <ctype.h>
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

static int compare(const void *a, const void *b) {
    return *(const int *) a - *(const int *) b;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int count;
    char **lines = split_lines(file_content, &count);
    // With the outlet and the device
    int *adapters = malloc((count + 2) * sizeof(int));
    adapters[0] = 0;
    for (int i = 0; i < count; i++) {
        adapters[i + 1] = atoi(lines[i]);
    }
    qsort(adapters, count + 1, sizeof(int), compare);
    count += 2;
    adapters[count - 1] = adapters[count - 2] + 3;

    int ones = 0;
    int threes = 0;
    for (int i = 1; i < count; i++) {
        int difference = adapters[i] - adapters[i - 1];
        if (difference == 1) ones++;
        if (difference == 3) threes++;
    }
    int part_1_res = ones * threes;

    // Part 2: the ways to reach an adapter are the sum of the ways to reach
    // the adapters up to 3 jolts below it
    long long *ways = calloc(adapters[count - 1] + 1, sizeof(long long));
    ways[0] = 1;
    for (int i = 1; i < count; i++) {
        for (int step = 1; step <= 3 && step <= adapters[i]; step++) {
            ways[adapters[i]] += ways[adapters[i] - step];
        }
    }
    long long part_2_res = ways[adapters[count - 1]];

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
