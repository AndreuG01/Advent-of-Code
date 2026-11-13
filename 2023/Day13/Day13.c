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

#define MAX_SIZE 32

typedef struct {
    char cells[MAX_SIZE][MAX_SIZE];
    int rows, cols;
} Pattern;

// A value of -1 means there is no reflection
typedef struct {
    int vertical, horizontal;
} Reflection;

static Pattern transpose(const Pattern *pattern) {
    Pattern res = {.rows = pattern->cols, .cols = pattern->rows};
    for (int i = 0; i < pattern->rows; i++) {
        for (int j = 0; j < pattern->cols; j++) res.cells[j][i] = pattern->cells[i][j];
    }
    return res;
}

static bool vertical_reflection(const Pattern *pattern, int col) {
    for (int i = 0; i < pattern->rows; i++) {
        for (int j = 0; j < pattern->cols; j++) {
            int sym_col = col * 2 + 1 - j;
            if (0 <= sym_col && sym_col < pattern->cols && pattern->cells[i][j] != pattern->cells[i][sym_col]) {
                return false;
            }
        }
    }
    return true;
}

static int find_reflection(const Pattern *pattern, int avoid) {
    for (int col = 0; col < pattern->cols - 1; col++) {
        if (col != avoid && vertical_reflection(pattern, col)) return col;
    }
    return -1;
}

static Reflection process_pattern(const Pattern *pattern, Reflection avoid) {
    Pattern transposed_pattern = transpose(pattern);
    return (Reflection){find_reflection(pattern, avoid.vertical), find_reflection(&transposed_pattern, avoid.horizontal)};
}

static int compute_score(Reflection pat) {
    if (pat.vertical >= 0) return pat.vertical + 1;
    if (pat.horizontal >= 0) return (pat.horizontal + 1) * 100;
    return 0;
}

static int process_pattern2(const Pattern *pattern) {
    Reflection none = {-1, -1};
    Reflection pat = process_pattern(pattern, none);

    for (int i = 0; i < pattern->rows; i++) {
        for (int j = 0; j < pattern->cols; j++) {
            Pattern copy_pat = *pattern;
            copy_pat.cells[i][j] = pattern->cells[i][j] == '.' ? '#' : '.';

            Reflection pat2 = process_pattern(&copy_pat, pat);
            if (pat2.vertical >= 0 || pat2.horizontal >= 0) return compute_score(pat2);
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    int part1_res = 0;
    int part2_res = 0;

    int i = 0;
    while (i < num_lines) {
        Pattern pattern = {.rows = 0};
        pattern.cols = strlen(lines[i]);
        while (i < num_lines && lines[i][0] != '\0') {
            memcpy(pattern.cells[pattern.rows++], lines[i], pattern.cols);
            i++;
        }
        i++; // The empty line between patterns

        part1_res += compute_score(process_pattern(&pattern, (Reflection){-1, -1}));
        part2_res += process_pattern2(&pattern);
    }

    printf("Part 1 res: %d\n", part1_res);
    printf("Part 2 res: %d\n", part2_res);
    return 0;
}
