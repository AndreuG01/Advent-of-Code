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

static int priority(char repeated) {
    if (repeated >= 'a' && repeated <= 'z') return repeated - 'a' + 1;
    return repeated - 'A' + 1 + 26;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < count; i++) {
        int length = strlen(lines[i]);
        char *c2 = lines[i] + length / 2;
        for (int j = 0; j < length / 2; j++) {
            if (strchr(c2, lines[i][j])) {
                part_1_res += priority(lines[i][j]);
                break;
            }
        }
    }

    for (int i = 0; i + 2 < count; i += 3) {
        for (char *c = lines[i]; *c; c++) {
            if (strchr(lines[i + 1], *c) && strchr(lines[i + 2], *c)) {
                part_2_res += priority(*c);
                break;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
