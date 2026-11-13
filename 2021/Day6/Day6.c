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

static long long sum(const long long *values) {
    long long total = 0;
    for (int i = 0; i < 9; i++) total += values[i];
    return total;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // Fish with the same timer behave the same, so only count how many there are
    long long fish_per_timer[9] = {0};
    for (char *field = strtok(file_content[0], ","); field != NULL; field = strtok(NULL, ",")) {
        fish_per_timer[atoi(field)]++;
    }

    long long part_1_res = 0;

    for (int day = 0; day < 256; day++) {
        long long new_fish = fish_per_timer[0];
        memmove(fish_per_timer, fish_per_timer + 1, 8 * sizeof(long long));
        fish_per_timer[6] += new_fish;
        fish_per_timer[8] = new_fish;
        if (day == 79) part_1_res = sum(fish_per_timer);
    }

    long long part_2_res = sum(fish_per_timer);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
