#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The whole file, without the whitespace at the end
static char *read_file(const char *path) {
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
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// The numbers are never negative, so these can't be confused with them
enum { OPEN = -1, CLOSE = -2, PLUS = -3, TIMES = -4 };

static long long operand(const long long *tokens, int size, int *pos, bool addition_first);

// Evaluates from pos to the closing parenthesis, and leaves pos after it.
// With addition_first, the sums are kept in value and multiplied at the end
static long long evaluate(const long long *tokens, int size, int *pos, bool addition_first) {
    long long product = 1;
    long long value = operand(tokens, size, pos, addition_first);
    while (*pos < size && tokens[*pos] != CLOSE) {
        long long operation = tokens[*pos];
        (*pos)++;
        long long right = operand(tokens, size, pos, addition_first);
        if (operation == PLUS) {
            value += right;
        } else if (addition_first) {
            product *= value;
            value = right;
        } else {
            value *= right;
        }
    }
    return product * value;
}

static long long operand(const long long *tokens, int size, int *pos, bool addition_first) {
    if (tokens[*pos] == OPEN) {
        (*pos)++;
        long long value = evaluate(tokens, size, pos, addition_first);
        (*pos)++;  // skip the ")"
        return value;
    }
    return tokens[(*pos)++];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    long long tokens[256];
    for (int i = 0; i < num_lines; i++) {
        int size = 0;
        for (char *c = lines[i]; *c; c++) {
            if (*c == '(') tokens[size++] = OPEN;
            else if (*c == ')') tokens[size++] = CLOSE;
            else if (*c == '+') tokens[size++] = PLUS;
            else if (*c == '*') tokens[size++] = TIMES;
            else if (isdigit((unsigned char) *c)) {
                long long value = 0;
                while (isdigit((unsigned char) c[1])) value = value * 10 + (*c++ - '0');
                tokens[size++] = value * 10 + (*c - '0');
            }
        }
        int pos = 0;
        part_1_res += evaluate(tokens, size, &pos, false);
        pos = 0;
        part_2_res += evaluate(tokens, size, &pos, true);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
