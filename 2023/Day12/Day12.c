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

#define MAX_LENGTH 256
#define MAX_GROUPS 128

// Dynamic programming: ways[pos][group] = ways to place combinations[group..] in arrangement[pos..]
static long long count_arrangements(const char *arrangement, const int *combinations, int groups) {
    static long long ways[MAX_LENGTH + 2][MAX_GROUPS + 1];
    int length = strlen(arrangement);
    memset(ways, 0, sizeof(ways));
    ways[length][groups] = 1;
    ways[length + 1][groups] = 1;

    for (int pos = length - 1; pos >= 0; pos--) {
        for (int group = groups; group >= 0; group--) {
            long long res = 0;
            if (arrangement[pos] != '#') {
                res += ways[pos + 1][group]; // This spring can be operational
            }

            if (arrangement[pos] != '.' && group < groups) {
                // A group can start here
                int end = pos + combinations[group];
                bool fits = end <= length;
                for (int i = pos; fits && i < end; i++) fits = arrangement[i] != '.';
                if (fits && (end == length || arrangement[end] != '#')) {
                    res += ways[end + 1][group + 1]; // One operational spring after the group
                }
            }
            ways[pos][group] = res;
        }
    }
    return ways[0][0];
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    long long part1_res = 0;
    long long part2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        char *arrangement = lines[i];
        char *groups_text = strchr(arrangement, ' ');
        *groups_text++ = '\0';

        int combinations[MAX_GROUPS];
        int groups = 0;
        char *num = strtok(groups_text, ",");
        while (num != NULL) {
            combinations[groups++] = atoi(num);
            num = strtok(NULL, ",");
        }

        part1_res += count_arrangements(arrangement, combinations, groups);

        // Part 2: five copies of the row, joined by ?
        char unfolded[MAX_LENGTH] = "";
        for (int copy = 0; copy < 5; copy++) {
            if (copy > 0) strcat(unfolded, "?");
            strcat(unfolded, arrangement);
            for (int j = 0; j < groups; j++) combinations[copy * groups + j] = combinations[j];
        }
        part2_res += count_arrangements(unfolded, combinations, groups * 5);
    }

    printf("Part 1 res: %lld\n", part1_res);
    printf("Part 2 res: %lld\n", part2_res);
    return 0;
}
