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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

typedef struct {
    int id;
    int minutes[60];  // how many days the guard slept during that minute
} Guard;

static int compare_lines(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

static int total(const Guard *guard) {
    int res = 0;
    for (int m = 0; m < 60; m++) res += guard->minutes[m];
    return res;
}

// The first minute with the largest count
static int favourite(const Guard *guard) {
    int best = 0;
    for (int m = 0; m < 60; m++) {
        if (guard->minutes[m] > guard->minutes[best]) best = m;
    }
    return best;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // The timestamps sort as plain text, so sorting the lines puts them in order
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    qsort(lines, num_lines, sizeof(char *), compare_lines);

    Guard *guards = calloc(num_lines, sizeof(Guard));  // in the order they were first seen asleep
    int num_guards = 0;
    int guard = 0;
    int fell_asleep = 0;
    for (int i = 0; i < num_lines; i++) {
        char *line = lines[i];
        int minute = atoi(line + 15);
        if (strstr(line, "Guard")) {
            guard = atoi(strchr(line, '#') + 1);
        } else if (strstr(line, "falls asleep")) {
            fell_asleep = minute;
        } else {
            int index = 0;
            while (index < num_guards && guards[index].id != guard) index++;
            if (index == num_guards) guards[num_guards++].id = guard;
            for (int m = fell_asleep; m < minute; m++) guards[index].minutes[m]++;
        }
    }

    // Strategy 1: the guard who sleeps the most, and their favourite minute
    Guard *sleepiest = &guards[0];
    for (int i = 0; i < num_guards; i++) {
        if (total(&guards[i]) > total(sleepiest)) sleepiest = &guards[i];
    }
    part_1_res = sleepiest->id * favourite(sleepiest);

    // Strategy 2: the guard who sleeps the most on the same minute
    Guard *steadiest = &guards[0];
    for (int i = 0; i < num_guards; i++) {
        if (guards[i].minutes[favourite(&guards[i])] > steadiest->minutes[favourite(steadiest)]) {
            steadiest = &guards[i];
        }
    }
    part_2_res = steadiest->id * favourite(steadiest);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
