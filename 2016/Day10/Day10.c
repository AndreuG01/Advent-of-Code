#include <ctype.h>
#include <stdbool.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_NUMBERS 1024
#define BOT 0
#define OUTPUT 1

typedef struct {
    int kind, number;
} Target;

static int chips[2][MAX_NUMBERS][2];
static int held[2][MAX_NUMBERS];
static Target rules[MAX_NUMBERS][2];

static void give(int kind, int number, int value) {
    if (held[kind][number] < 2) chips[kind][number][held[kind][number]++] = value;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    // The chips part 1 asks about: the example uses other values
    bool is_example = strstr(argv[1], "example") != NULL;
    int wanted_low = is_example ? 2 : 17;
    int wanted_high = is_example ? 5 : 61;

    for (int i = 0; i < num_lines; i++) {
        int value, bot, low, high;
        char low_kind[8], high_kind[8];
        // e.g. "value 5 goes to bot 2"
        if (sscanf(lines[i], "value %d goes to bot %d", &value, &bot) == 2) {
            give(BOT, bot, value);
        } else {
            // e.g. "bot 2 gives low to bot 1 and high to output 0"
            sscanf(lines[i], "bot %d gives low to %7s %d and high to %7s %d", &bot, low_kind, &low, high_kind, &high);
            rules[bot][0] = (Target){strcmp(low_kind, "bot") == 0 ? BOT : OUTPUT, low};
            rules[bot][1] = (Target){strcmp(high_kind, "bot") == 0 ? BOT : OUTPUT, high};
        }
    }

    // Only a bot holding two chips can act, and each bot does so exactly once
    int ready[MAX_NUMBERS * 2];
    int num_ready = 0;
    for (int bot = 0; bot < MAX_NUMBERS; bot++) {
        if (held[BOT][bot] == 2) ready[num_ready++] = bot;
    }
    while (num_ready > 0) {
        int bot = ready[--num_ready];
        int first = chips[BOT][bot][0], second = chips[BOT][bot][1];
        int values[2] = {first < second ? first : second, first < second ? second : first};
        held[BOT][bot] = 0;
        if (values[0] == wanted_low && values[1] == wanted_high) part_1_res = bot;

        for (int i = 0; i < 2; i++) {
            Target next = rules[bot][i];
            give(next.kind, next.number, values[i]);
            if (next.kind == BOT && held[BOT][next.number] == 2) ready[num_ready++] = next.number;
        }
    }

    part_2_res = chips[OUTPUT][0][0] * chips[OUTPUT][1][0] * chips[OUTPUT][2][0];

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
