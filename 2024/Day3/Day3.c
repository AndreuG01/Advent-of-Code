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

// Reads a number of 1 to 3 digits at *position, moving past it. Returns -1 if there is none.
static int read_number(const char *text, size_t *position) {
    int digits = 0, value = 0;
    while (isdigit((unsigned char)text[*position]) && digits < 3) {
        value = value * 10 + (text[*position] - '0');
        digits++;
        (*position)++;
    }
    return digits > 0 ? value : -1;
}

int main(int argc, char **argv) {
    char *file_content = read_text(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;
    bool do_operation = true;

    for (size_t start = 0; file_content[start]; start++) {
        if (strncmp(file_content + start, "do()", 4) == 0) {
            do_operation = true;
        } else if (strncmp(file_content + start, "don't()", 7) == 0) {
            do_operation = false;
        } else if (strncmp(file_content + start, "mul(", 4) == 0) {
            // mul(X,Y), where X and Y have 1 to 3 digits
            size_t i = start + 4;
            int num_1 = read_number(file_content, &i);
            if (num_1 < 0 || file_content[i] != ',') continue;
            i++;
            int num_2 = read_number(file_content, &i);
            if (num_2 < 0 || file_content[i] != ')') continue;
            part_1_res += num_1 * num_2;
            if (do_operation) part_2_res += num_1 * num_2;
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
