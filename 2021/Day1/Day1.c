#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int *numbers = malloc(num_lines * sizeof(int));
    for (int i = 0; i < num_lines; i++) numbers[i] = atoi(file_content[i]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 1; i < num_lines; i++) {
        if (numbers[i] > numbers[i - 1]) part_1_res++;
    }

    for (int i = 3; i < num_lines; i++) {
        if (numbers[i - 2] + numbers[i - 1] + numbers[i] > numbers[i - 3] + numbers[i - 2] + numbers[i - 1]) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
