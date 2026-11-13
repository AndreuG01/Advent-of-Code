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

#define MAX_NUMBERS 64

// Reads numbers until the text ends or stops being a number
static int numbers(char *text, int *nums) {
    int count = 0;
    char *end;
    while (true) {
        long num = strtol(text, &end, 10);
        if (end == text) return count;
        nums[count++] = num;
        text = end;
    }
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    long long part_1_res = 0;
    long long part_2_res = 0;
    long long *copies = malloc(num_lines * sizeof(long long)); // copies[i] = how many instances of card i we have
    for (int i = 0; i < num_lines; i++) copies[i] = 1;

    for (int i = 0; i < num_lines; i++) {
        int win_nums[MAX_NUMBERS], my_nums[MAX_NUMBERS];
        int num_win = numbers(strchr(lines[i], ':') + 1, win_nums);
        int num_my = numbers(strchr(lines[i], '|') + 1, my_nums);

        int points = 0;
        for (int a = 0; a < num_my; a++) {
            for (int b = 0; b < num_win; b++) {
                if (my_nums[a] == win_nums[b]) points++;
            }
        }
        if (points > 0) part_1_res += 1LL << (points - 1);

        // Every instance of this card wins one copy of each of the next cards
        for (int j = i + 1; j < i + 1 + points && j < num_lines; j++) {
            copies[j] += copies[i];
        }
    }

    for (int i = 0; i < num_lines; i++) part_2_res += copies[i];

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
