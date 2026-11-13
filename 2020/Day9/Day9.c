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

static bool is_sum_of_two(long long target, const long long *previous, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (previous[i] + previous[j] == target && previous[i] != previous[j]) return true;
        }
    }
    return false;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int count;
    char **lines = split_lines(file_content, &count);
    long long *numbers = malloc(count * sizeof(long long));
    for (int i = 0; i < count; i++) {
        numbers[i] = atoll(lines[i]);
    }
    int preamble = count < 100 ? 5 : 25;  // the example uses a shorter preamble

    for (int i = preamble; i < count; i++) {
        if (!is_sum_of_two(numbers[i], numbers + i - preamble, preamble)) {
            part_1_res = numbers[i];
            break;
        }
    }

    // Part 2: all numbers are positive, so a window that grows on the right
    // when the sum is short and shrinks on the left when it is too big finds the range
    int start = 0;
    long long total = 0;
    for (int end = 0; end < count; end++) {
        total += numbers[end];
        while (total > part_1_res) {
            total -= numbers[start];
            start++;
        }
        if (total == part_1_res && end > start) {
            long long lowest = numbers[start];
            long long highest = numbers[start];
            for (int i = start; i <= end; i++) {
                if (numbers[i] < lowest) lowest = numbers[i];
                if (numbers[i] > highest) highest = numbers[i];
            }
            part_2_res = lowest + highest;
            break;
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
