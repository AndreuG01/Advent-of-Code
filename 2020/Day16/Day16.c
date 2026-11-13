#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 32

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

// Cuts the text at every empty line and returns the blocks
static char **split_blocks(char *text, int *count) {
    int capacity = 1;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) capacity++;
    char **blocks = malloc(capacity * sizeof(char *));
    *count = 0;
    blocks[(*count)++] = text;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) {
        c[0] = '\0';
        blocks[(*count)++] = c + 2;
    }
    return blocks;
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

typedef struct {
    char field[40];
    int ranges[4];  // low 1, high 1, low 2, high 2
} Rule;

static Rule rules[MAX_FIELDS];
static int num_rules;

static int parse_ticket(char *line, int *ticket) {
    int size = 0;
    for (char *text = strtok(line, ","); text != NULL; text = strtok(NULL, ",")) {
        ticket[size++] = atoi(text);
    }
    return size;
}

static bool fits(int value, const Rule *rule) {
    return (rule->ranges[0] <= value && value <= rule->ranges[1])
        || (rule->ranges[2] <= value && value <= rule->ranges[3]);
}

static bool fits_any(int value) {
    for (int i = 0; i < num_rules; i++) {
        if (fits(value, &rules[i])) return true;
    }
    return false;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;

    int num_blocks;
    char **blocks = split_blocks(file_content, &num_blocks);

    char **rule_lines = split_lines(blocks[0], &num_rules);
    for (int i = 0; i < num_rules; i++) {
        // e.g. "class: 1-3 or 5-7"
        char *ranges = strstr(rule_lines[i], ": ");
        *ranges = '\0';
        strcpy(rules[i].field, rule_lines[i]);
        int *r = rules[i].ranges;
        sscanf(ranges + 2, "%d-%d or %d-%d", &r[0], &r[1], &r[2], &r[3]);
    }

    int count;
    char **my_lines = split_lines(blocks[1], &count);
    int my_ticket[MAX_FIELDS];
    int size = parse_ticket(my_lines[1], my_ticket);

    char **nearby_lines = split_lines(blocks[2], &count);
    int (*valid_tickets)[MAX_FIELDS] = malloc(count * sizeof(*valid_tickets));
    int num_valid = 0;
    for (int i = 1; i < count; i++) {
        int *ticket = valid_tickets[num_valid];
        parse_ticket(nearby_lines[i], ticket);
        bool valid = true;
        for (int j = 0; j < size; j++) {
            if (!fits_any(ticket[j])) {
                part_1_res += ticket[j];
                valid = false;
            }
        }
        if (valid) num_valid++;
    }

    // Part 2: each field starts with the positions where all the tickets fit,
    // one bit per position...
    uint64_t candidates[MAX_FIELDS] = {0};
    for (int i = 0; i < num_rules; i++) {
        for (int position = 0; position < size; position++) {
            bool all = true;
            for (int j = 0; j < num_valid; j++) {
                if (!fits(valid_tickets[j][position], &rules[i])) all = false;
            }
            if (all) candidates[i] |= 1ull << position;
        }
    }

    // ...and a field with only one position left takes it from the others
    int positions[MAX_FIELDS];
    int found = 0;
    while (found < num_rules) {
        for (int i = 0; i < num_rules; i++) {
            if (__builtin_popcountll(candidates[i]) == 1) {
                int position = __builtin_ctzll(candidates[i]);
                positions[i] = position;
                found++;
                for (int j = 0; j < num_rules; j++) {
                    candidates[j] &= ~(1ull << position);
                }
            }
        }
    }

    long long part_2_res = 1;
    for (int i = 0; i < num_rules; i++) {
        if (strncmp(rules[i].field, "departure", 9) == 0) part_2_res *= my_ticket[positions[i]];
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
