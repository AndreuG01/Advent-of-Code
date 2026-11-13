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

static int compare_ints(const void *first, const void *second) {
    return *(const int *)first - *(const int *)second;
}

static long long summatory(long long number) {
    return number * (number + 1) / 2;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int *numbers = malloc((strlen(file_content[0]) + 1) * sizeof(int));
    int amount = 0;
    for (char *field = strtok(file_content[0], ","); field != NULL; field = strtok(NULL, ",")) {
        numbers[amount++] = atoi(field);
    }
    qsort(numbers, amount, sizeof(int), compare_ints);

    // If we sort the numbers, the position closer to all the others is the middle one
    int mid_position = numbers[amount / 2];
    long long part_1_res = 0;
    for (int i = 0; i < amount; i++) part_1_res += abs(numbers[i] - mid_position);

    long long part_2_res = -1;
    for (int i = 0; i < amount; i++) {
        long long total = 0;
        for (int j = 0; j < amount; j++) total += summatory(abs(i - numbers[j]));
        if (part_2_res == -1 || total < part_2_res) part_2_res = total;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
