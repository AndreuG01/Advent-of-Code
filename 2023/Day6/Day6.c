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

#define MAX_RACES 16

static long long compute_combinations(long long time, long long distance) {
    long long res = 0;
    for (long long j = 0; j <= time; j++) {
        if (j * (time - j) > distance) res++;
    }
    return res;
}

// Reads the numbers of a line, and also the number made by joining all of them
static int read_numbers(char *line, long long *nums, long long *joined) {
    int count = 0;
    char joined_text[64] = "";
    char *word = strtok(strchr(line, ':') + 1, " ");
    while (word != NULL) {
        nums[count++] = atoll(word);
        strcat(joined_text, word);
        word = strtok(NULL, " ");
    }
    *joined = atoll(joined_text);
    return count;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    long long times[MAX_RACES], distances[MAX_RACES];
    long long time_part2, distance_part2;
    int num_races = read_numbers(lines[0], times, &time_part2);
    read_numbers(lines[1], distances, &distance_part2);

    long long part1_res = 1;
    for (int i = 0; i < num_races; i++) {
        part1_res *= compute_combinations(times[i], distances[i]);
    }

    long long part2_res = compute_combinations(time_part2, distance_part2);

    printf("Part 1 res: %lld\n", part1_res);
    printf("Part 2 res: %lld\n", part2_res);
    return 0;
}
