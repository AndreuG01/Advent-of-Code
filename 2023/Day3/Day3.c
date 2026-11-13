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

static bool is_part(char c) {
    return c != '.' && !isdigit((unsigned char)c);
}

int main(int argc, char **argv) {
    int num_rows;
    char **file_content = split_lines(read_file(argv[1]), &num_rows);
    int num_cols = strlen(file_content[0]);

    long long part_1_res = 0;
    long long part_2_res = 0;
    // For every cell: how many numbers touch it, and their product
    int *gear_count = calloc(num_rows * num_cols, sizeof(int));
    long long *gear_product = malloc(num_rows * num_cols * sizeof(long long));
    for (int i = 0; i < num_rows * num_cols; i++) gear_product[i] = 1;

    for (int i = 0; i < num_rows; i++) {
        char *line = file_content[i];
        int j = 0;
        while (j < num_cols) {
            if (!isdigit((unsigned char)line[j])) {
                j++;
                continue;
            }
            int start = j;
            long long num = 0;
            while (j < num_cols && isdigit((unsigned char)line[j])) {
                num = num * 10 + (line[j] - '0');
                j++;
            }
            int end = j - 1;

            // Look at every cell around the number
            bool is_part_number = false;
            for (int row = i - 1; row <= i + 1; row++) {
                for (int col = start - 1; col <= end + 1; col++) {
                    if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) continue;
                    if (row == i && col >= start && col <= end) continue;
                    char sym = file_content[row][col];
                    is_part_number = is_part_number || is_part(sym);
                    if (sym == '*') {
                        gear_count[row * num_cols + col]++;
                        gear_product[row * num_cols + col] *= num;
                    }
                }
            }
            if (is_part_number) part_1_res += num;
        }
    }

    for (int i = 0; i < num_rows * num_cols; i++) {
        if (gear_count[i] == 2) part_2_res += gear_product[i];
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
