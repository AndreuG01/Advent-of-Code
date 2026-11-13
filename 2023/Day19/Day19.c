#include <ctype.h>
#include <stdbool.h>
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

#define NUM_NAMES (27 * 27 * 27)
#define MAX_RULES 8
#define ACCEPTED (-1)
#define REJECTED (-2)

typedef struct {
    int category; // Position in "xmas", -1 for the last rule of a workflow
    char operator;
    long long value;
    int target;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int length;
} Workflow;

typedef struct {
    long long low, high;
} Span;

static Workflow workflows[NUM_NAMES];

// Names have at most 3 lowercase letters, so they fit in a number in base 27
static int workflow_id(const char *name) {
    if (strcmp(name, "A") == 0) return ACCEPTED;
    if (strcmp(name, "R") == 0) return REJECTED;
    int res = 0;
    for (int i = 0; name[i]; i++) res = res * 27 + name[i] - 'a' + 1;
    return res;
}

static bool is_accepted(const long long *part) {
    int name = workflow_id("in");
    while (name != ACCEPTED && name != REJECTED) {
        Workflow *workflow = &workflows[name];
        for (int i = 0; i < workflow->length; i++) {
            Rule *rule = &workflow->rules[i];
            bool matches = rule->category < 0
                || (rule->operator == '<' && part[rule->category] < rule->value)
                || (rule->operator == '>' && part[rule->category] > rule->value);
            if (matches) {
                name = rule->target;
                break;
            }
        }
    }
    return name == ACCEPTED;
}

// ranges[category] = lowest and highest of the parts still in this branch
static long long count_accepted(int name, const Span *start_ranges) {
    if (name == REJECTED) return 0;
    if (name == ACCEPTED) {
        long long res = 1;
        for (int i = 0; i < 4; i++) res *= start_ranges[i].high - start_ranges[i].low + 1;
        return res;
    }

    Span ranges[4];
    memcpy(ranges, start_ranges, sizeof(ranges));

    long long res = 0;
    Workflow *workflow = &workflows[name];
    for (int i = 0; i < workflow->length; i++) {
        Rule *rule = &workflow->rules[i];
        if (rule->category < 0) {
            res += count_accepted(rule->target, ranges);
            break;
        }

        Span curr = ranges[rule->category];
        Span matching = curr;
        Span rest = curr;
        if (rule->operator == '<') {
            if (rule->value - 1 < matching.high) matching.high = rule->value - 1;
            if (rule->value > rest.low) rest.low = rule->value;
        } else {
            if (rule->value + 1 > matching.low) matching.low = rule->value + 1;
            if (rule->value < rest.high) rest.high = rule->value;
        }

        if (matching.low <= matching.high) {
            ranges[rule->category] = matching;
            res += count_accepted(rule->target, ranges);
        }
        if (rest.low > rest.high) break;
        ranges[rule->category] = rest;
    }
    return res;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    int line = 0;
    for (; lines[line][0] != '\0'; line++) {
        char *name = lines[line];
        char *rules_text = strchr(name, '{');
        *rules_text++ = '\0';
        rules_text[strlen(rules_text) - 1] = '\0'; // The closing }
        Workflow *workflow = &workflows[workflow_id(name)];

        char *text = strtok(rules_text, ",");
        while (text != NULL) {
            Rule *rule = &workflow->rules[workflow->length++];
            char *target = strchr(text, ':');
            if (target != NULL) {
                *target++ = '\0';
                rule->category = strchr("xmas", text[0]) - "xmas";
                rule->operator = text[1];
                rule->value = atoll(text + 2);
                rule->target = workflow_id(target);
            } else {
                rule->category = -1;
                rule->target = workflow_id(text);
            }
            text = strtok(NULL, ",");
        }
    }

    long long part_1_res = 0;
    for (line++; line < num_lines; line++) {
        long long part[4];
        sscanf(lines[line], "{x=%lld,m=%lld,a=%lld,s=%lld}", &part[0], &part[1], &part[2], &part[3]);

        if (is_accepted(part)) part_1_res += part[0] + part[1] + part[2] + part[3];
    }

    Span all[4] = {{1, 4000}, {1, 4000}, {1, 4000}, {1, 4000}};
    long long part_2_res = count_accepted(workflow_id("in"), all);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
