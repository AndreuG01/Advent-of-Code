#include <ctype.h>
#include <stdbool.h>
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

static bool caught(int depth, int scan_range, int delay) {
    // A scanner is back at the top every 2 * (range - 1) picoseconds
    return (depth + delay) % (2 * (scan_range - 1)) == 0;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int count;
    char **lines = split_lines(file_content, &count);
    int *depths = malloc(count * sizeof(int));
    int *ranges = malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) sscanf(lines[i], "%d: %d", &depths[i], &ranges[i]);

    for (int i = 0; i < count; i++) {
        if (caught(depths[i], ranges[i], 0)) part_1_res += depths[i] * ranges[i];
    }

    while (1) {
        bool safe = true;
        for (int i = 0; i < count && safe; i++) {
            if (caught(depths[i], ranges[i], part_2_res)) safe = false;
        }
        if (safe) break;
        part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
