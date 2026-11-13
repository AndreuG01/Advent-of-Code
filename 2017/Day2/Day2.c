#include <ctype.h>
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

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int line_count;
    char **lines = split_lines(file_content, &line_count);
    for (int line = 0; line < line_count; line++) {
        int row[64];
        int size = 0;
        for (char *word = strtok(lines[line], " \t"); word != NULL; word = strtok(NULL, " \t")) {
            row[size++] = atoi(word);
        }
        int smallest = row[0];
        int largest = row[0];
        for (int i = 0; i < size; i++) {
            if (row[i] < smallest) smallest = row[i];
            if (row[i] > largest) largest = row[i];
        }
        part_1_res += largest - smallest;
        for (int a = 0; a < size; a++) {
            for (int b = 0; b < size; b++) {
                if (row[a] != row[b] && row[a] % row[b] == 0) {
                    part_2_res += row[a] / row[b];
                }
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
