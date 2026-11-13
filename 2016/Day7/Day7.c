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

#define MAX_PARTS 64

static bool has_abba(const char *text) {
    for (int i = 0; text[i] && text[i + 1] && text[i + 2] && text[i + 3]; i++) {
        if (text[i] == text[i + 3] && text[i + 1] == text[i + 2] && text[i] != text[i + 1]) return true;
    }
    return false;
}

static bool supports_tls(char **parts, int num_parts) {
    bool found = false;
    for (int i = 0; i < num_parts; i++) {
        if (has_abba(parts[i])) {
            if (i % 2 == 1) return false;  // inside a hypernet sequence
            found = true;
        }
    }
    return found;
}

static bool supports_ssl(char **parts, int num_parts) {
    for (int i = 0; i < num_parts; i += 2) {
        const char *part = parts[i];
        for (int j = 0; part[j] && part[j + 1] && part[j + 2]; j++) {
            char a = part[j], b = part[j + 1];
            if (a == part[j + 2] && a != b) {
                char bab[4] = {b, a, b, '\0'};
                for (int k = 1; k < num_parts; k += 2) {
                    if (strstr(parts[k], bab) != NULL) return true;
                }
            }
        }
    }
    return false;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        // Splitting on the brackets leaves the hypernet sequences at the odd positions
        char *parts[MAX_PARTS];
        int num_parts = 0;
        for (char *part = strtok(lines[i], "[]"); part != NULL; part = strtok(NULL, "[]")) {
            parts[num_parts++] = part;
        }
        part_1_res += supports_tls(parts, num_parts);
        part_2_res += supports_ssl(parts, num_parts);
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
