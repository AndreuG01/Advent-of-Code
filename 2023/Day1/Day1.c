#include <ctype.h>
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

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);
    const char *digits[] = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        char *line = lines[i];
        int first_1 = -1, last_1 = -1, first_2 = -1, last_2 = -1;
        for (int pos = 0; line[pos]; pos++) {
            if (isdigit((unsigned char)line[pos])) {
                last_1 = last_2 = line[pos] - '0';
                if (first_1 < 0) first_1 = last_1;
                if (first_2 < 0) first_2 = last_2;
            }
            for (int digit = 0; digit < 9; digit++) {
                if (strncmp(line + pos, digits[digit], strlen(digits[digit])) == 0) {
                    last_2 = digit + 1;
                    if (first_2 < 0) first_2 = last_2;
                }
            }
        }
        if (first_1 >= 0) part_1_res += first_1 * 10 + last_1;
        if (first_2 >= 0) part_2_res += first_2 * 10 + last_2;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
