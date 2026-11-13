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

static long long *numbers;
static int n;

static int index_of(const int *values, int value) {
    for (int i = 0; i < n; i++) {
        if (values[i] == value) return i;
    }
    return -1;
}

static long long grove_coordinates(long long key, int rounds) {
    // Numbers repeat, so what moves around are their original positions
    int *order = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) order[i] = i;

    for (int round = 0; round < rounds; round++) {
        for (int i = 0; i < n; i++) {
            int position = index_of(order, i);
            memmove(order + position, order + position + 1, (n - position - 1) * sizeof(int));
            long long target = (position + numbers[i] * key) % (n - 1);
            if (target < 0) target += n - 1;
            memmove(order + target + 1, order + target, (n - 1 - target) * sizeof(int));
            order[target] = i;
        }
    }

    int zero_index = 0;
    while (numbers[zero_index] != 0) zero_index++;
    int zero_position = index_of(order, zero_index);

    long long res = 0;
    for (int offset = 1000; offset <= 3000; offset += 1000) {
        res += numbers[order[(zero_position + offset) % n]] * key;
    }
    free(order);
    return res;
}

int main(int argc, char **argv) {
    char **lines = split_lines(read_file(argv[1]), &n);

    numbers = malloc(n * sizeof(long long));
    for (int i = 0; i < n; i++) numbers[i] = atoll(lines[i]);

    long long part_1_res = grove_coordinates(1, 1);
    long long part_2_res = grove_coordinates(811589153, 10);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
