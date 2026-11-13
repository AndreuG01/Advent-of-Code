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

static int count_steps(char **lines, int size, bool strange) {
    int *offsets = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) offsets[i] = atoi(lines[i]);
    int position = 0;
    int steps = 0;
    while (position >= 0 && position < size) {
        int jump = offsets[position];
        offsets[position] += strange && jump >= 3 ? -1 : 1;
        position += jump;
        steps++;
    }
    free(offsets);
    return steps;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int size;
    char **lines = split_lines(file_content, &size);

    int part_1_res = count_steps(lines, size, false);
    int part_2_res = count_steps(lines, size, true);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
