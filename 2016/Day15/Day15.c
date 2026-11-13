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

static long long first_time(const int (*discs)[2], int num_discs) {
    long long time = 0;
    long long step = 1;
    for (int i = 0; i < num_discs; i++) {
        int positions = discs[i][0], start = discs[i][1];
        // The capsule reaches disc i at time + i + 1. Moving by the product of the
        // sizes of the discs already solved keeps those at position 0
        while ((start + time + i + 1) % positions != 0) time += step;
        step *= positions;
    }
    return time;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_discs;
    char **lines = split_lines(file_content, &num_discs);

    int (*discs)[2] = malloc((num_discs + 1) * sizeof(int[2]));
    for (int i = 0; i < num_discs; i++) {
        // e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
        int number;
        sscanf(lines[i], "Disc #%d has %d positions; at time=0, it is at position %d.", &number, &discs[i][0], &discs[i][1]);
    }

    long long part_1_res = first_time(discs, num_discs);
    discs[num_discs][0] = 11;
    discs[num_discs][1] = 0;
    long long part_2_res = first_time(discs, num_discs + 1);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
