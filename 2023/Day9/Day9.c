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

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_NUMBERS 64

static bool all_zero(long long *nums, int length) {
    for (int i = 0; i < length; i++) {
        if (nums[i] != 0) return false;
    }
    return true;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    long long part1_res = 0;
    long long part2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        // Row r of sequences has lengths[0] - r numbers
        static long long sequences[MAX_NUMBERS][MAX_NUMBERS];
        int length = 0;
        char *val = strtok(lines[i], " ");
        while (val != NULL) {
            sequences[0][length++] = atoll(val);
            val = strtok(NULL, " ");
        }

        int rows = 1;
        while (!all_zero(sequences[rows - 1], length - rows + 1)) {
            for (int j = 0; j < length - rows; j++) {
                sequences[rows][j] = sequences[rows - 1][j + 1] - sequences[rows - 1][j];
            }
            rows++;
        }

        // Extrapolating forwards and backwards, from the bottom row to the top one
        long long forwards = 0;
        long long backwards = 0;
        for (int row = rows - 2; row >= 0; row--) {
            forwards = sequences[row][length - row - 1] + forwards;
            backwards = sequences[row][0] - backwards;
        }
        part1_res += forwards;
        part2_res += backwards;
    }

    printf("Part 1 res: %lld\n", part1_res);
    printf("Part 2 res: %lld\n", part2_res);
    return 0;
}
