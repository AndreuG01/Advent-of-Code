#include <ctype.h>
#include <limits.h>
#include <stdint.h>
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

// A set of steps is a bit mask, with A as bit 0
static uint32_t requirements[26];
static uint32_t steps = 0;

static uint32_t bit(int step) {
    return (uint32_t)1 << step;
}

static int is_available(int step, uint32_t done, uint32_t started) {
    return (steps & bit(step)) && !(started & bit(step)) && (requirements[step] & ~done) == 0;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char part_1_res[27] = "";
    int part_2_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    for (int i = 0; i < num_lines; i++) {
        // e.g. "Step C must be finished before step A can begin."
        int before = lines[i][5] - 'A';
        int after = lines[i][36] - 'A';
        requirements[after] |= bit(before);
        steps |= bit(before) | bit(after);
    }

    uint32_t order = 0;
    int length = 0;
    while (order != steps) {
        int next = 0;
        while (!is_available(next, order, order)) next++;
        order |= bit(next);
        part_1_res[length++] = 'A' + next;
    }
    part_1_res[length] = '\0';

    // The example has fewer workers and shorter steps than the real input
    int workers = 5;
    int base_time = 60;
    if (strstr(argv[1], "example")) {
        workers = 2;
        base_time = 0;
    }

    uint32_t done = 0;
    uint32_t started = 0;
    int ends[26] = {0};  // second each running step ends, 0 if it isn't running
    int num_running = 0;
    int second = 0;
    while (done != steps) {
        for (int step = 0; step < 26; step++) {
            if (is_available(step, done, started) && num_running < workers) {
                ends[step] = second + base_time + step + 1;
                started |= bit(step);
                num_running++;
            }
        }

        // Jump to the moment the next step ends
        second = INT_MAX;
        for (int step = 0; step < 26; step++) {
            if (ends[step] != 0 && ends[step] < second) second = ends[step];
        }
        for (int step = 0; step < 26; step++) {
            if (ends[step] == second) {
                ends[step] = 0;
                done |= bit(step);
                num_running--;
            }
        }
    }
    part_2_res = second;

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
