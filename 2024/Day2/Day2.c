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

#define MAX_NUMS 32

static bool is_valid_1(const int *nums, int count) {
    // Valid if all increasing or decreasing, that is, all differences are positive or negative
    bool all_positive = true, all_negative = true, all_small = true;
    for (int i = 1; i < count; i++) {
        int diff = nums[i] - nums[i - 1];
        if (diff <= 0) all_positive = false;
        if (diff >= 0) all_negative = false;
        if (abs(diff) < 1 || abs(diff) > 3) all_small = false;
    }
    return (all_positive || all_negative) && all_small;
}

static bool is_valid_2(const int *nums, int count) {
    for (int i = 0; i < count; i++) {
        int tmp[MAX_NUMS];
        int tmp_count = 0;
        for (int j = 0; j < count; j++) {
            if (i != j) tmp[tmp_count++] = nums[j];
        }
        if (is_valid_1(tmp, tmp_count)) return true;
    }
    return false;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;
    for (int line = 0; line < num_lines; line++) {
        int line_nums[MAX_NUMS];
        int count = 0;
        for (char *num = strtok(file_content[line], " "); num != NULL; num = strtok(NULL, " ")) {
            line_nums[count++] = atoi(num);
        }
        if (is_valid_1(line_nums, count)) part_1_res++;
        if (is_valid_2(line_nums, count)) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
