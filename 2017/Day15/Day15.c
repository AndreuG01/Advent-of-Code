#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

#define FACTOR_A 16807
#define FACTOR_B 48271
#define DIVISOR 2147483647
#define LOW_BITS 0xFFFF

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int line_count;
    char **lines = split_lines(file_content, &line_count);
    uint64_t start_a = atoll(strrchr(lines[0], ' ') + 1);
    uint64_t start_b = atoll(strrchr(lines[1], ' ') + 1);

    int part_1_res = 0;
    int part_2_res = 0;

    uint64_t a = start_a;
    uint64_t b = start_b;
    for (int i = 0; i < 40000000; i++) {
        a = a * FACTOR_A % DIVISOR;
        b = b * FACTOR_B % DIVISOR;
        if ((a & LOW_BITS) == (b & LOW_BITS)) part_1_res++;
    }

    // Part 2: each generator only hands over multiples of 4 and 8
    a = start_a;
    b = start_b;
    for (int i = 0; i < 5000000; i++) {
        a = a * FACTOR_A % DIVISOR;
        while (a % 4 != 0) a = a * FACTOR_A % DIVISOR;
        b = b * FACTOR_B % DIVISOR;
        while (b % 8 != 0) b = b * FACTOR_B % DIVISOR;
        if ((a & LOW_BITS) == (b & LOW_BITS)) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
