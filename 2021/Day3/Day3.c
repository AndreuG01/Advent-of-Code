#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

static int count_zeros(char **numbers, int amount, int position) {
    int zeros = 0;
    for (int i = 0; i < amount; i++) {
        if (numbers[i][position] == '0') zeros++;
    }
    return zeros;
}

static int find_rating(char **original, int amount, int most_common) {
    char **numbers = malloc(amount * sizeof(char *));
    memcpy(numbers, original, amount * sizeof(char *));

    int idx_to_compare = 0;
    while (amount != 1) {
        // Every time that we remove elements, we have to recalculate the frequencies
        int zeros_win = count_zeros(numbers, amount, idx_to_compare) > amount / 2;
        char keep = zeros_win == most_common ? '0' : '1';
        int remaining = 0;
        for (int i = 0; i < amount; i++) {
            if (numbers[i][idx_to_compare] == keep) numbers[remaining++] = numbers[i];
        }
        amount = remaining;
        idx_to_compare++;
    }
    int rating = strtol(numbers[0], NULL, 2);
    free(numbers);
    return rating;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int gamma_rate = 0;
    int epsilon_rate = 0;
    int length = strlen(file_content[0]);
    for (int i = 0; i < length; i++) {
        int zeros_win = count_zeros(file_content, num_lines, i) > num_lines / 2;
        gamma_rate = gamma_rate * 2 + !zeros_win;
        epsilon_rate = epsilon_rate * 2 + zeros_win;
    }

    int part_1_res = gamma_rate * epsilon_rate;
    int part_2_res = find_rating(file_content, num_lines, 1) * find_rating(file_content, num_lines, 0);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
