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

static int compare(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int *left_nums = malloc(sizeof(int) * num_lines);
    int *right_nums = malloc(sizeof(int) * num_lines);
    for (int i = 0; i < num_lines; i++) {
        sscanf(file_content[i], "%d %d", &left_nums[i], &right_nums[i]);
    }
    qsort(left_nums, num_lines, sizeof(int), compare);
    qsort(right_nums, num_lines, sizeof(int), compare);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (int i = 0; i < num_lines; i++) {
        part_1_res += abs(right_nums[i] - left_nums[i]);
        int right_counter = 0;
        for (int j = 0; j < num_lines; j++) {
            if (right_nums[j] == left_nums[i]) right_counter++;
        }
        part_2_res += (ll)left_nums[i] * right_counter;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
