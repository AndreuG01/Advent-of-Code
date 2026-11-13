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

typedef struct {
    long long start, end;
} Range;

static int by_start(const void *a, const void *b) {
    long long first = ((const Range *)a)->start, second = ((const Range *)b)->start;
    return (first > second) - (first < second);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_ranges;
    char **lines = split_lines(file_content, &num_ranges);

    long long part_1_res = 0;
    long long part_2_res = 0;

    // The example uses a smaller range of addresses
    long long max_ip = strstr(argv[1], "example") != NULL ? 9 : 4294967295LL;

    Range *ranges = malloc(num_ranges * sizeof(Range));
    for (int i = 0; i < num_ranges; i++) sscanf(lines[i], "%lld-%lld", &ranges[i].start, &ranges[i].end);
    qsort(ranges, num_ranges, sizeof(Range), by_start);

    long long lowest = -1;
    long long next_free = 0;  // lowest address not blocked by the ranges seen so far
    for (int i = 0; i < num_ranges; i++) {
        if (ranges[i].start > next_free) {
            if (lowest == -1) lowest = next_free;
            part_2_res += ranges[i].start - next_free;
        }
        if (ranges[i].end + 1 > next_free) next_free = ranges[i].end + 1;
    }

    if (max_ip + 1 > next_free) part_2_res += max_ip + 1 - next_free;
    part_1_res = lowest == -1 ? next_free : lowest;

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
