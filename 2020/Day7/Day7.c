#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOURS 1024
#define MAX_INNER 8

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

typedef struct {
    int amount;
    int colour;
} Bag;

typedef struct {
    char name[40];
    Bag bags[MAX_INNER];
    int num_bags;
    int contains_gold;  // -1 until it is known
} Rule;

static Rule rules[MAX_COLOURS];
static int num_rules = 0;

// The position of the colour in rules, adding it the first time
static int colour_id(const char *name) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].name, name) == 0) return i;
    }
    strcpy(rules[num_rules].name, name);
    rules[num_rules].contains_gold = -1;
    return num_rules++;
}

static bool contains_gold(int colour, int gold) {
    Rule *rule = &rules[colour];
    if (rule->contains_gold == -1) {
        rule->contains_gold = 0;
        for (int i = 0; i < rule->num_bags; i++) {
            if (rule->bags[i].colour == gold || contains_gold(rule->bags[i].colour, gold)) {
                rule->contains_gold = 1;
                break;
            }
        }
    }
    return rule->contains_gold;
}

static long long bags_inside(int colour) {
    long long res = 0;
    for (int i = 0; i < rules[colour].num_bags; i++) {
        Bag bag = rules[colour].bags[i];
        res += bag.amount * (1 + bags_inside(bag.colour));
    }
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    for (int i = 0; i < num_lines; i++) {
        // e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
        char *inner = strstr(lines[i], " bags contain ");
        *inner = '\0';
        inner += strlen(" bags contain ");
        int outer = colour_id(lines[i]);

        if (strcmp(inner, "no other bags.") != 0) {
            for (char *text = strtok(inner, ","); text != NULL; text = strtok(NULL, ",")) {
                int amount;
                char first[20], second[20], name[40];
                sscanf(text, " %d %19s %19s", &amount, first, second);
                snprintf(name, sizeof(name), "%s %s", first, second);
                int colour = colour_id(name);
                Rule *rule = &rules[outer];
                rule->bags[rule->num_bags++] = (Bag) {amount, colour};
            }
        }
    }

    int gold = colour_id("shiny gold");
    for (int colour = 0; colour < num_rules; colour++) {
        if (contains_gold(colour, gold)) part_1_res++;
    }

    long long part_2_res = bags_inside(gold);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
