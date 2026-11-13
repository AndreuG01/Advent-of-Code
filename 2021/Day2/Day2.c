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

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    long long horizontal_count = 0;
    long long vertical_count = 0;

    long long horizontal_count_2 = 0;
    long long vertical_count_2 = 0;
    long long aim = 0;

    for (int i = 0; i < num_lines; i++) {
        char direction[16];
        int number;
        sscanf(file_content[i], "%15s %d", direction, &number);
        if (strcmp(direction, "forward") == 0) {
            horizontal_count += number;
            horizontal_count_2 += number;
            vertical_count_2 += number * aim;
        } else if (strcmp(direction, "down") == 0) {
            vertical_count += number;
            aim += number;
        } else if (strcmp(direction, "up") == 0) {
            vertical_count -= number;
            aim -= number;
        }
    }

    long long part_1_res = horizontal_count * vertical_count;
    long long part_2_res = horizontal_count_2 * vertical_count_2;

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
