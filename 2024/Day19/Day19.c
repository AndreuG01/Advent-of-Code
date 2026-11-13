#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

#define MAX_PATTERNS 1024

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    char *patterns[MAX_PATTERNS];
    int num_patterns = 0;
    for (char *pattern = strtok(file_content[0], ", "); pattern != NULL; pattern = strtok(NULL, ", ")) {
        patterns[num_patterns++] = pattern;
    }

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (int line = 2; line < num_lines; line++) {
        const char *design = file_content[line];
        int length = strlen(design);
        // ways[i] counts the arrangements of the design from position i on. Every
        // arrangement starts with some towel that matches the beginning, followed
        // by any arrangement of what is left.
        ll *ways = calloc(length + 1, sizeof(ll));
        ways[length] = 1;
        for (int i = length - 1; i >= 0; i--) {
            for (int p = 0; p < num_patterns; p++) {
                int towel_length = strlen(patterns[p]);
                if (strncmp(design + i, patterns[p], towel_length) == 0) ways[i] += ways[i + towel_length];
            }
        }
        if (ways[0] > 0) part_1_res++;
        part_2_res += ways[0];
        free(ways);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
