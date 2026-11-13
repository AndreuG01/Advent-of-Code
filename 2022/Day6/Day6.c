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

static int find_marker(const char *s, int size) {
    int length = strlen(s);
    for (int i = 0; i < length - size; i++) {
        bool seen[256] = {false};
        int different = 0;
        for (int j = i; j < i + size; j++) {
            if (!seen[(unsigned char)s[j]]) different++;
            seen[(unsigned char)s[j]] = true;
        }
        if (different == size) return i + size;
    }
    return 0;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    // The example has several signals, one per line
    for (int i = 0; i < count; i++) {
        printf("Part 1 res: %d\n", find_marker(lines[i], 4));
        printf("Part 2 res: %d\n", find_marker(lines[i], 14));
    }
    return 0;
}
